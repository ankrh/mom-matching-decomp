/*
 * FUN_63790: runs the diplomacy session with the wizard diplomacy_wizard: returns 0 at once for messages 54 and 1; otherwise opens the screen, shows the pending message or the main menu until done, then restores the game screen.
 * FUN_6395A: draws the diplomacy screen and displays the current message for modes 0 through 2.
 * Append_Incentive_Text: appends a diplomacy incentive, a spell's name and " spell" or an amount and " gold", to message_text.
 * FUN_63A7D: draws the diplomacy screen and displays the message, adjusting text spacing if it is too tall.
 * FUN_63B23: runs the diplomacy main menu loop, greying out options by relations, ending with a reply if the wizard is too hostile, and dispatching to the proposal, threat and other submenus until the player leaves.
 * FUN_63CC5: shows a six-option diplomacy menu, greying out options by the wizards' relations, resolves the chosen proposal, and shows the reply.
 * FUN_64104: prompts for a wizard to declare war on or break a treaty with and returns the selection.
 * FUN_6423A: picks the reply message (a stored or random variant for proposal messages by result), shows it, and waits until the player dismisses it.
 * FUN_643DB: offers a spell or gold as an additional bargaining condition and applies the accepted payment.
 * FUN_6462E: draws the diplomacy screen and displays the current message.
 * FUN_646A2: shows the treaty-breaking/threat menu; breaks the pact, or rolls a threat whose outcome may declare war, cede a spell or pay gold, then shows the reply.
 * FUN_64A7C: returns 0 if mode is already cur_music_mode; else, when background_music is 1, plays sound wizard_music_1 (mode 0 or 1) or wizard_music_2 (mode 2), and stores mode in cur_music_mode.
 * FUN_64AC1: updates and draws the image at (107, 13) according to portrait_mood and the frame count, advancing states 0-2 when the count reaches 24.
 * FUN_64C83: opens the diplomacy screen: loads the wizard's two MUSIC entries and the DIPLOMAC images, draws the background and relation images twice, runs FUN_65006 unless diplomacy_mode is 1, then calls FUN_64E3C.
 * FUN_64E3C: allocates diplomacy buffers and loads the wizard, background, and diplomacy images.
 * FUN_64FAD: draws two diplomacy images selected by the current wizard's relation value.
 * FUN_65006: loads and draws a wizard-specific diplomacy image over five frames.
 * FUN_650AD: an empty routine; nothing calls it.
 * Fortress_Landmass_Unit_Costs: sums the production cost of two wizards' units on the landmass of the second one's fortress; returns 0 if either is the neutral player.
 */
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
    Set_Redraw_Routine(FUN_6395A, 3);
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
    FUN_64C83();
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
        input = FUN_1FC38();
        switch (diplomacy_mode) {
        case 6:
            FUN_6423A(cur_message, 3);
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
            FUN_6395A();
            FUN_06DC3();
            Wait_Ticks_After_Mark(3);
        }
    }
    Fade_Music_And_Stop_Sound();
    Disable_Redraw_Routine();
    Clear_Controls();
    cur_screen = 6;
    FUN_06E38();
    screen_transition = 2;
    Load_World_Data_Space();
    FUN_9545B(1);
    FUN_3A631();
    FUN_45064();
}

void far FUN_6395A(void)
{
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    if (diplomacy_mode != 1) FUN_64AC1();
    FUN_13913(95, 1, portrait_frame_picture);
    FUN_64FAD();
    switch (diplomacy_mode) {
    case 0:
    case 1:
    case 2:
        Set_Font_Style_Shadow_Down(4, 4);
        Set_Text_Shadow_Color(0);
        Set_Text_Background_Color(187);
        Set_Font_Line_Spacing(1);
        FUN_682D9(cur_message, diplomacy_wizard);
        FUN_0E3D1(38, 140, 245, message_text, 0);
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

void far FUN_63A7D(void)
{
    register int height;
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    FUN_64AC1();
    FUN_13913(95, 1, portrait_frame_picture);
    FUN_64FAD();
    Set_Font_Style_Shadow_Down(4, 4);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(1);
    height = Get_Wrapped_Text_Height(245, message_text);
    if (height > 39) {
        Set_Font_Line_Spacing(0);
        height = Get_Wrapped_Text_Height(245, message_text);
    }
    FUN_0E3D1(38, 138, 245, message_text, 0);
}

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
        FUN_66A49(human_player, diplomacy_wizard, 0);
        if (wizard_records[0].gold < 25 && num_tradable_spells == 0) active[2] = 0;
        if (Lowest_Diplomacy_Interest() < -100) {
            FUN_6423A(71, 3);
            done = 1;
            continue;
        }
        Set_Redraw_Routine(FUN_63A7D, 3);
        Set_Input_Delay(1);
        strcpy(message_text, serve_prompt);
        for (i = 0; i < 7; i++) strcpy(menu_options[i], diplomacy_menu_options[i]);
        Set_Font(1, 4, 3);
        Set_Text_Background_Color(187);
        choice = FUN_1F4B7(38, 142, 245, "", menu_options[0], 100, &choice, active, 15, 11, 0, 0, 0, -1);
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
            FUN_66AB0();
            if (cur_message == 71) done = 1;
            break;
        case 3:
            FUN_67051();
            break;
        }
    }
    Set_Redraw_Routine(FUN_6395A, 3);
    Set_Input_Delay(1);
}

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
    choice = FUN_1F4B7(38, 142, 245, "", menu_options[0], 100, &choice, active, 15, 11, 0, 0, 0, -1);
    switch (choice) {
    case 0:
        if (wizard_records[0].relations[diplomacy_wizard] > 10) result = FUN_65A1E(75, 0);
        else result = 0;
        if (result == 1 || result == 2) result = FUN_643DB(result);
        if (result == 3) Set_Treaty(0, diplomacy_wizard, 1);
        msg = 51;
        break;
    case 1:
        if (wizard_records[0].relations[diplomacy_wizard] > 50) result = FUN_65A1E(125, 0);
        else result = 0;
        if (result == 1 || result == 2) result = FUN_643DB(result);
        if (result == 3) Set_Treaty(0, diplomacy_wizard, 2);
        msg = 52;
        break;
    case 2:
        result = FUN_65A1E(60, 0);
        if (result == 1 || result == 2) result = FUN_643DB(result);
        if (result == 3) FUN_65DE2(0, diplomacy_wizard);
        Lower_Diplomacy_Interest(0, diplomacy_wizard);
        Lower_Diplomacy_Interest(0, diplomacy_wizard);
        msg = 53;
        break;
    case 3:
        war_target = FUN_64104(0);
        result = 2;
        msg = 56;
        if (war_target != 0) {
            if (wizard_records[0].treaty[diplomacy_wizard] == 2 && wizard_records[0].treaty[war_target] == 3) {
                if (FUN_0FFA8(8) < 5) result = 3;
                else result = 2;
            } else {
                unused = wizard_records[diplomacy_wizard].treaty[war_target] * 30 + 150;
                result = FUN_65A1E(wizard_records[diplomacy_wizard].relations[war_target] + 150, 0);
            }
            if (result == 1 || result == 2) result = FUN_643DB(result);
            if (result == 3) FUN_6652C(diplomacy_wizard, war_target);
            msg = 56;
        } else choice = -1;
        break;
    case 4:
        requested_target = FUN_64104(1);
        if (requested_target != 0) {
            if (wizard_records[diplomacy_wizard].relations[0] > 24) {
                result = FUN_65A1E(wizard_records[diplomacy_wizard].relations[requested_target] + 175, 0);
                if (result == 1 || result == 2) result = FUN_643DB(result);
                if (result == 3) FUN_66736(diplomacy_wizard, requested_target);
            } else result = 2;
            msg = 55;
        } else choice = -1;
        break;
    case 5:
        choice = -1;
        break;
    }
    if (choice != -1 && result != 1) FUN_6423A(msg, result);
}

int far FUN_64104(int mode)
{
    int choice, count;
    int i;
    count = mode == 0 ? num_war_targets : num_allies;
    for (i = 0; i < count; i++) {
        strcpy(menu_options[i], "[ ");
        if (mode == 0) strcat(menu_options[i], wizard_records[war_target_list[i]].name);
        else strcat(menu_options[i], wizard_records[ally_list[i]].name);
    }
    strcpy(menu_options[i], "[ Forget It");
    menu_options[i + 1][0] = 0;
    strcpy(message_text, mode == 0 ? "Who should I declare war on?" : "Who should I break my treaty with?");
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(187);
    choice = FUN_1F4B7(38, 142, 245, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
    if (choice == -1) return 0;
    if (choice == count) return 0;
    if (mode == 0) return war_target_list[choice];
    else return ally_list[choice];
}

void far FUN_6423A(int msg, int result)
{
    int done, handle;
    register int m, special;
    m = msg;
    special = 0;
    if (m == 57) special = 1;
    if (m >= 58 && m <= 66) special = 1;
    if (m >= 51 && m <= 56) special = 1;
    cur_message = m;
    if (special == 1) {
        switch (result) {
        case 0:
        case 1:
        case 2:
            if (wizard_records[0].reply_message[diplomacy_wizard] != 0 && FUN_0FFA8(2) == 1) {
                cur_message = wizard_records[0].reply_message[diplomacy_wizard];
                wizard_records[0].reply_message[diplomacy_wizard] = 0;
            } else if (wizard_records[0].broken_treaty[diplomacy_wizard] != 0 && FUN_0FFA8(4) == 1) {
                wizard_records[0].broken_treaty[diplomacy_wizard] = 0;
                cur_message = 58;
            } else cur_message = 57;
            break;
        case 3:
            if (FUN_0FFA8(4) == 1 && wizard_records[0].tribute_spell[diplomacy_wizard] != 0) {
                reply_spell = wizard_records[0].tribute_spell[diplomacy_wizard];
                wizard_records[0].tribute_spell[diplomacy_wizard] = 0;
                cur_message = 54;
            } else cur_message = m;
            break;
        }
    } else cur_message = m;
    Set_Redraw_Routine(FUN_6462E, 3);
    Set_Input_Delay(1);
    message_variant = -1;
    FUN_682D9(cur_message, diplomacy_wizard);
    done = 0;
    Clear_Controls();
    handle = Add_Click_Area(0, 0, 319, 199, "", -1);
    while (done == 0) {
        Mark_Time();
        if (FUN_1FC38()) done = 1;
        if (done == 0) {
            FUN_6462E();
            FUN_06DC3();
            Wait_Ticks_After_Mark(3);
        }
    }
    Clear_Controls();
}

int far FUN_643DB(int mode)
{
    register int amount, available;
    int unit, choice, unused, kind, height;
    char text[80], name[30];
    unused = 0;
    amount = ((FUN_0FFA8(8) + FUN_0FFA8(8)) * game_turn / 25) * 25;
    if (amount > wizard_records[0].gold) amount = 0;
    FUN_66A49(0, diplomacy_wizard, game_turn);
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
    if (FUN_0FFA8(2) == 1) {
        strcpy(message_text, "Perhaps if you were to throw in ");
        strcat(message_text, text);
        strcat(message_text, " we could deal.");
    } else {
        strcpy(message_text, "If you also offer me ");
        strcat(message_text, text);
        strcat(message_text, " I would accept.");
    }
    Set_Redraw_Routine(FUN_6462E, 3);
    Set_Input_Delay(1);
    choice = 0;
    ((void (far *)(int, int))Set_Font)(4, 4);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(1);
    height = Get_Wrapped_Text_Height(245, message_text, 0);
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(187);
    choice = FUN_1F4B7(38, height + 142, 245, "", "" - 0x46, 12, &choice, 0, 15, 11, 0, 0, 0, -1);
    if (choice == -1 || choice == 1) return 1;
    if (kind == 0) FUN_65CBF(diplomacy_wizard, unit);
    else {
        wizard_records[0].gold -= amount;
        Add_Gold(diplomacy_wizard, amount);
    }
    return 3;
}

void far FUN_6462E(void)
{
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    FUN_64AC1();
    FUN_64FAD();
    FUN_13913(95, 1, portrait_frame_picture);
    Set_Font_Style_Shadow_Down(4, 4);
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(187);
    Set_Font_Line_Spacing(1);
    FUN_0E3D1(38, 140, 245, message_text, 0);
}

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
    choice = FUN_1F4B7(38, 142, 245, "", menu_options[0], 100, &choice, active, 15, 11, 0, 0, 0, -1);
    result = 3;
    switch (choice) {
    case 0:
    case 1:
        FUN_66736(0, diplomacy_wizard);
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
        roll = personality_relation_bonus[wizard_records[diplomacy_wizard].personality] + wizard_records[0].hidden_relations[diplomacy_wizard] + pct + FUN_0FFA8(100) + FUN_0FFA8(100);
        wizard_records[0].diplomacy_reaction[diplomacy_wizard] -= FUN_0FFA8(5);
        wizard_records[0].threats[diplomacy_wizard] = wizard_records[0].threats[diplomacy_wizard] + 1;
        wizard_records[0].relations[diplomacy_wizard] = wizard_records[0].relations[diplomacy_wizard] - FUN_0FFA8(15);
        wizard_records[0].treaty_interest[diplomacy_wizard] = -120;
        if (wizard_records[0].relations[diplomacy_wizard] < -100) wizard_records[0].relations[diplomacy_wizard] = -100;
        wizard_records[diplomacy_wizard].relations[0] = wizard_records[0].relations[diplomacy_wizard];
        if (roll < 90) {
            if (roll < 0) {
                FUN_6652C(0, diplomacy_wizard);
                msg = 39;
            } else msg = 67;
        } else {
            msg = 67;
            if (roll >= 200) {
                FUN_66A49(diplomacy_wizard, 0, 0);
                if (num_tradable_spells > 0) {
                    wizard_records[0].peace_turns[diplomacy_wizard] = FUN_0FFA8(15) + 5;
                    msg = 70;
                    reply_spell = tradable_spells[0];
                    FUN_65CBF(0, reply_spell);
                }
            } else if (roll >= 90) {
                amount = (long)(FUN_0FFA8(8) + 2) * game_turn / 25 * 25;
                if (wizard_records[diplomacy_wizard].gold < amount) {
                    if (wizard_records[diplomacy_wizard].gold > 0) amount = wizard_records[diplomacy_wizard].gold / 4;
                    else amount = 0;
                }
                if (amount != 0) {
                    wizard_records[0].peace_turns[diplomacy_wizard] = FUN_0FFA8(15) + 5;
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
    if (choice != -1 && result != 1 && choice != 3) FUN_6423A(msg, result);
}

int far FUN_64A7C(int mode)
{
    if (mode == cur_music_mode) return 0;
    if (background_music == 1) {
        switch (mode) {
        case 0:
            FUN_2467B(wizard_music_1);
            break;
        case 1:
            FUN_2467B(wizard_music_1);
            break;
        case 2:
            FUN_2467B(wizard_music_2);
            break;
        }
    }
    cur_music_mode = mode;
}

void far FUN_64AC1(void)
{
    register int x, y;
    int frame, i;
    x = 107;
    y = 13;
    if (portrait_mood != drawn_portrait_mood) {
        switch (portrait_mood) {
        case 0: FUN_13D2C(portrait_appear_image, 0); break;
        case 1: FUN_13D2C(portrait_appear_image, 0); break;
        case 2: FUN_13D2C(portrait_appear_image, 0); break;
        case 3: FUN_13D2C(mood_portrait_picture, 0); break;
        case 4: FUN_13D2C(mood_portrait_picture, 1); break;
        case 5: FUN_13D2C(portrait_appear_image, 0); break;
        case 6: FUN_13D2C(portrait_appear_image, 0); break;
        case 7: FUN_13D2C(mood_portrait_picture, 2); break;
        }
    }
    frame = FUN_13DA9(portrait_appear_image);
    Set_Draw_To_Back_Page();
    switch (portrait_mood) {
    case 0:
    case 1:
        if (frame < 24) {
            FUN_13D2C(portrait_appear_image, 0);
            for (i = 0; i <= frame; i++) FUN_13913(x, y, portrait_appear_image);
        } else {
            FUN_13D2C(mood_portrait_picture, 0);
            FUN_13913(x, y, mood_portrait_picture);
            portrait_mood = 3;
        }
        break;
    case 2:
        if (frame < 24) {
            FUN_13D2C(portrait_appear_image, 0);
            for (i = 0; i <= frame; i++) FUN_13913(x, y, portrait_appear_image);
        } else {
            portrait_mood = 4;
            FUN_13D2C(mood_portrait_picture, 0);
            FUN_13913(x, y, mood_portrait_picture);
            FUN_13913(x, y, mood_portrait_picture);
        }
        break;
    case 3:
        FUN_13D2C(mood_portrait_picture, 0);
        FUN_13913(x, y, mood_portrait_picture);
        break;
    case 4:
        FUN_13D2C(mood_portrait_picture, 0);
        FUN_13913(x, y, mood_portrait_picture);
        FUN_13913(x, y, mood_portrait_picture);
        break;
    case 7:
        FUN_13D2C(mood_portrait_picture, 0);
        FUN_13913(x, y, mood_portrait_picture);
        FUN_13913(x, y, mood_portrait_picture);
        FUN_13913(x, y, mood_portrait_picture);
        break;
    case 5: break;
    }
    drawn_portrait_mood = portrait_mood;
}

void far FUN_64C83(void)
{
    int unused;
    register int i;
    Fade_Music_And_Stop_Sound();
    FUN_3A674();
    Save_World_Data_Space();
    city_list = (struct City_Data far *)Segment_To_Far_Pointer(FUN_07D1E(world_data_space, 0x2CA));
    wizard_music_1 = FUN_08283("MUSIC", wizard_records[diplomacy_wizard].portrait * 2 + 41, world_data_space);
    wizard_music_2 = FUN_08283("MUSIC", wizard_records[diplomacy_wizard].portrait * 2 + 42, world_data_space);
    unused = (wizard_records[0].relations[diplomacy_wizard] + 100) / 20;
    left_relation_images = FUN_07AD2(22);
    right_relation_images = FUN_07B09(22);
    diplomacy_background = FUN_08266("DIPLOMAC", 0, screen_space);
    for (i = 0; i < 11; i++) left_relation_images[i] = FUN_08283("DIPLOMAC", i + 2, screen_space);
    for (i = 0; i < 11; i++) right_relation_images[i] = FUN_08283("DIPLOMAC", i + 13, screen_space);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    FUN_13913(0, 0, diplomacy_background);
    FUN_64FAD();
    Clear_Controls();
    Apply_Palette();
    FUN_225C1();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, 319, 199, 0);
    FUN_13913(0, 0, diplomacy_background);
    FUN_64FAD();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    if (diplomacy_mode != 1) FUN_65006();
    FUN_64E3C();
}

void far FUN_64E3C(void)
{
    int mood, unused;
    register int i;
    mood = wizard_records[diplomacy_wizard].portrait + 24;
    unused = (wizard_records[0].relations[diplomacy_wizard] + 100) / 20;
    message_text = FUN_07AD2(220);
    message_cache = FUN_07B09(220);
    for (i = 0; i < 7; i++) menu_options[i] = FUN_07B09(100);
    for (i = 0; i < 6; i++) g_C312[i] = FUN_07B09(50);
    g_C31E = FUN_07B09(20);
    war_target_list = FUN_07B09(20);
    ally_list = FUN_07B09(20);
    left_relation_images = FUN_07B09(22);
    right_relation_images = FUN_07B09(22);
    mood_portrait_picture = FUN_08266("MOODWIZ", wizard_records[diplomacy_wizard].portrait, screen_space);
    portrait_frame_picture = FUN_08283("BACKGRND", 18, screen_space);
    portrait_appear_image = FUN_08283("DIPLOMAC", mood, screen_space);
    for (i = 0; i < 11; i++) left_relation_images[i] = FUN_08283("DIPLOMAC", i + 2, screen_space);
    for (i = 0; i < 11; i++) right_relation_images[i] = FUN_08283("DIPLOMAC", i + 13, screen_space);
}

void far FUN_64FAD(void)
{
    register int mood;
    mood = (wizard_records[diplomacy_wizard].relations[0] + 100) / 20;
    FUN_13913(64, 58, left_relation_images[mood]);
    FUN_13913(233, 58, right_relation_images[mood]);
}

void far FUN_65006(void)
{
    int mood, image;
    register int i;
    mood = wizard_records[diplomacy_wizard].portrait + 38;
    image = FUN_08266("DIPLOMAC", mood, screen_space);
    portrait_frame_picture = FUN_08283("BACKGRND", 18, screen_space);
    Mark_Time();
    Wait_Ticks_After_Mark(6);
    for (i = 0; i < 5; i++) {
        Mark_Time();
        Set_Draw_To_Back_Page();
        FUN_13913(107, 13, image);
        FUN_13913(95, 1, portrait_frame_picture);
        FUN_06DC3();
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

