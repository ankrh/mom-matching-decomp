/*
 * The diplomacy screen: the other wizard's portrait and mood, and the human player's menus of
 * treaties, threats, tribute and spell exchange.
 */
#include "GLOBALS.H"
int num_allies;
int *ally_list; /* wizard indexes of the diplomacy wizard's allies */
int *war_target_list; /* wizard indexes the diplomacy wizard may declare war on */
int unused_last_acceptance_score; /* below -75 refused, below 0 a counter-offer, else accepted */
char unused_C310[2];
char *unused_diplomacy_texts[6];
char *unused_diplomacy_buffer;
int debug_diplomacy = 0;
int num_war_targets = 0;
/* Changed in CP 1.60 (W604DIPL): the Threaten/Break Treaty entry reads Hostile Actions. */
char *diplomacy_menu_options[MAX_MENU_OPTIONS] = {"[ Propose Treaty", "[ Threaten/Break Treaty", "[ Offer Tribute",
    "[ Exchange Spells", "[ Good Bye", "", ""};
char *treaty_menu_options[MAX_MENU_OPTIONS] = {"[ Wizard Pact", "[ Alliance", "[ Peace Treaty",
    "[ Declaration of War on Another Wizard", "[ Break Alliance With Another Wizard", "[ Forget It", ""};
/* Changed in CP 1.60 (W604DIPL): its first two entries read Break Treaty and Declare War. */
char *threaten_menu_options[6] = {"[ Break Wizard Pact", "[ Break Alliance", "[ Threaten To Attack",
    "[ Forget It", "", 0};
char agree_options[4][12] = {"[ Agree    ", "[ Forget It"};
char *serve_prompt = "How may I serve you:";
char *propose_treaty_prompt = "You propose a treaty: ";
char *your_actions_prompt = "Your actions: ";

/*
 * Runs the diplomacy screen the player opens with diplomacy_wizard: shows the wizard's pending
 * message, or its greeting and then the diplomacy menu, then returns to the Magic screen.
 * Returns 0 at once, without opening the screen, for the thanks for a tribute; else nothing.
 */
int far Run_Diplomacy_Screen(void)
{
    int click_area;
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
    diplomacy_mode = DIPLOMACY_MESSAGE;
    cur_message = wizard_records[PLAYER_HUMAN].diplomacy_message[diplomacy_wizard];
    screen_transition = TRANSITION_NONE;
    if (cur_message == MESSAGE_THANKS_FOR_SPELL || cur_message == MESSAGE_THANKS_FOR_TRIBUTE) return 0;
    if (cur_message == MESSAGE_NONE) {
        diplomacy_mode = DIPLOMACY_MENU;
        Choose_Diplomacy_Opening();
    }
    Load_Diplomacy_Screen();
    message_variant = -1;
    /* LATENT BUG: a wizard's pending proposal would leave the player stuck on the diplomacy screen,
       no click or key ending it. The loop's first switch has no case for DIPLOMACY_PROPOSAL, which a
       pending proposal sets, so done is never set; none is pending when the player opens
       the screen, as Choose_Diplomacy_Messages queues them only at the end of a turn and
       Deliver_Diplomacy_Messages shows and clears them at once. */
    if ((cur_message >= MESSAGE_PROPOSES_WIZARD_PACT && cur_message <= MESSAGE_PROPOSES_PEACE) ||
        cur_message == MESSAGE_OFFERS_GOLD_FOR_WAR || cur_message == MESSAGE_ASKS_TO_TURN_ON_WIZARD) {
        proposal_message = cur_message;
        cur_message = MESSAGE_GREETS_WARMLY;
        diplomacy_mode = DIPLOMACY_PROPOSAL;
        requested_target = wizard_records[PLAYER_HUMAN].war_request_target[diplomacy_wizard];
    }
    click_area = NO_CONTROL;
    while (done == 0) {
        Mark_Time();
        input = Get_Input();
        switch (diplomacy_mode) {
        case DIPLOMACY_MESSAGE:
            Show_Diplomacy_Reply(cur_message, ANSWER_ACCEPTS);
            done = 1;
            break;
        case DIPLOMACY_MENU:
            if (input == -1) done = 1;
            if (input == click_area) {
                Run_Diplomacy_Menu();
                done = 1;
            }
            break;
        case DIPLOMACY_REFUSED:
            if (input == -1 || input == click_area) done = 1;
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
        if (done == 0) {
            Draw_Diplomacy_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(3);
        }
    }
    Fade_Music_And_Stop_Sound();
    Disable_Redraw_Routine();
    Clear_Controls();
    cur_screen = SCREEN_MAGIC;
    Fade_Out_4_Steps();
    screen_transition = TRANSITION_FADE_IN;
    Load_World_Data_Space();
    Replace_Known_Research_Spell(1);
    Load_Pictures_For_Overland();
    Play_Background_Music();
}

/* Redraws the diplomacy screen: the portrait (none in DIPLOMACY_REFUSED), its frame, the Relations
   images and, in modes 0 to 2, the wizard's current message cur_message at (38, 140). */
void far Draw_Diplomacy_Screen(void)
{
    Set_Draw_To_Back_Page();
    Restore_Back_Page_From_Page_2();
    if (diplomacy_mode != DIPLOMACY_REFUSED) Draw_Diplomacy_Portrait();
    Draw_Picture(95, 1, portrait_frame_picture);
    Draw_Relations_Images();
    switch (diplomacy_mode) {
    case DIPLOMACY_MENU:
    case DIPLOMACY_REFUSED:
    case DIPLOMACY_PROPOSAL:
        Set_Font_Style_Shadow_Down(4, 4);
        Set_Text_Shadow_Color(0);
        Set_Text_Background_Color(0xBB);
        Set_Font_Line_Spacing(1);
        Build_Diplomacy_Message(cur_message, diplomacy_wizard);
        Draw_Wrapped_Text(38, 140, 245, message_text, ALIGN_LEFT);
        break;
    }
}

/* Appends a diplomacy incentive to message_text: "<spell name> spell" if spell (a spell_data
   index) is not 0, else "<gold> gold"; appends nothing when gold is 0, even for a spell. */
int far Append_Incentive_Text(int spell, int gold)
{
    char text[30];

    /* BUG: a wizard whose proposal comes with a spell as its incentive names nothing in its
       counter-offer ("What if we were to also offer  as an incentive?"), though the player who
       accepts is given the spell. The routine returns at gold 0 before it looks at spell, and the
       incentive a wizard adds is a spell with no gold 1 time in 4. Fixed in CP 1.60 (W057DIPL). */
    if (gold == 0) {
        return 0;
    }
    if (spell != SPELL_NONE) {
        Far_String_Copy(text, 0, spell_data[spell].name);  /* the name opens the record */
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
    if (height > 39) {
        Set_Font_Line_Spacing(0);
        height = Get_Wrapped_Text_Height(245, message_text);  /* measured again, but never used */
    }
    Draw_Wrapped_Text(38, 138, 245, message_text, ALIGN_LEFT);
}

/*
 * Runs the diplomacy menu (Propose Treaty, Threaten/Break Treaty, Offer Tribute, Exchange Spells,
 * Good Bye) until the player says Good Bye or diplomacy_wizard, too annoyed, ends the talk (reply 71).
 */
void far Run_Diplomacy_Menu(void)
{
    int choice;
    int selectable[10];
    int i, done;

    done = 0;
    while (done == 0) {
        choice = 0;
        for (i = 0; i < 6; i++) selectable[i] = 1;
        if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] >= TREATY_WAR) {  /* at war */
            selectable[TALK_THREATEN] = 0;
            selectable[TALK_EXCHANGE_SPELLS] = 0;
        }
        List_Exchange_Spells_And_Costs(human_player, diplomacy_wizard, 0);
        if (wizard_records[PLAYER_HUMAN].gold < 25 && num_tradable_spells == 0) selectable[TALK_OFFER_TRIBUTE] = 0;
        if (Lowest_Diplomacy_Interest() < -100) {
            Show_Diplomacy_Reply(MESSAGE_TIRED_OF_TALKING, ANSWER_ACCEPTS);
            done = 1;
            continue;
        }
        Set_Redraw_Routine(Draw_Diplomacy_Menu_Screen, 3);
        Set_Input_Delay(1);
        strcpy(message_text, serve_prompt);
        for (i = 0; i < MAX_MENU_OPTIONS; i++) strcpy(menu_options[i], diplomacy_menu_options[i]);
        Set_Font(1, 4, 3);
        Set_Text_Background_Color(0xBB);
        choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, selectable, 15, 11, 0, 0, 0, -1);
        switch (choice) {
        case -1:
        case TALK_GOOD_BYE:
            done = 1;
            break;
        case TALK_PROPOSE_TREATY:
            Propose_Treaty();
            break;
        case TALK_THREATEN:
            Threaten_Or_Break_Treaty();
            break;
        case TALK_OFFER_TRIBUTE:
            Offer_Tribute();
            if (cur_message == MESSAGE_TIRED_OF_TALKING) done = 1;
            break;
        case TALK_EXCHANGE_SPELLS:
            Exchange_Spells();
            break;
        }
    }
    Set_Redraw_Routine(Draw_Diplomacy_Screen, 3);
    Set_Input_Delay(1);
}

/*
 * The player proposes a treaty to diplomacy_wizard: a Wizard Pact, an Alliance, a Peace Treaty, a
 * declaration of war on another wizard or the breaking of an alliance with one. Rolls its answer,
 * lets it ask for an incentive, makes the treaty if it accepts and shows its reply.
 * Changed in CP 1.60 (W058DIPL): the wizard's allies are not offered as war targets, and Break
 * Alliance needs a mood above 0 instead of above 24.
 * Changed in CP 1.60 (W449DIPL): a wizard still in peace treaty turns with the war target refuses
 * to declare war on it.
 * Changed in CP 1.60 (W453DIPL): Declare War On and Break Alliance With grow harder with the
 * target's army against the wizard's (100 times the ratio, less 75), and a peaceful personality
 * makes them harder instead of easier.
 * Changed in CP 1.60 (W524DIPL): a Peace Treaty proposal's difficulty is -20 instead of 60.
 */
void far Propose_Treaty(void)
{
    int choice, message, unused_treaty_bonus;
    int selectable[10];
    int result, i;  /* result: an ANSWER_ constant */

    choice = 0;
    for (i = 0; i < 6; i++) selectable[i] = 1;
    strcpy(message_text, propose_treaty_prompt);
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] != TREATY_NONE) selectable[PROPOSE_WIZARD_PACT] = 0;
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] >= TREATY_ALLIANCE) selectable[PROPOSE_ALLIANCE] = 0;
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] < TREATY_WAR) selectable[PROPOSE_PEACE] = 0;
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] >= TREATY_WAR) selectable[PROPOSE_WAR] = 0;
    num_war_targets = 0;
    for (i = 1; i < num_players; i++) {
        if (wizard_records[diplomacy_wizard].contacted[i] == 1 && wizard_records[PLAYER_HUMAN].contacted[i] == 1 &&
            wizard_records[diplomacy_wizard].treaty[i] < TREATY_WAR && i != diplomacy_wizard) {
            war_target_list[num_war_targets] = i;
            num_war_targets++;
        }
    }
    if (num_war_targets == 0) selectable[PROPOSE_WAR] = 0;
    num_allies = 0;
    for (i = 1; i < num_players; i++) {
        if (wizard_records[diplomacy_wizard].contacted[i] == 1 &&
            wizard_records[diplomacy_wizard].treaty[i] == TREATY_ALLIANCE && i != diplomacy_wizard) {
            ally_list[num_allies] = i;
            num_allies++;
        }
    }
    if (num_allies == 0) selectable[PROPOSE_BREAK_ALLIANCE] = 0;
    for (i = 0; i < 6; i++) strcpy(menu_options[i], treaty_menu_options[i]);
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(0xBB);
    Set_Font_Line_Spacing(2);
    choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, selectable, 15, 11, 0, 0, 0, -1);
    switch (choice) {
    case PROPOSE_WIZARD_PACT:
        if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] > 10)
            result = Roll_Proposal_Acceptance(75, INTEREST_TREATY);
        else result = ANSWER_REFUSES;
        if (result == ANSWER_WANTS_SPELL || result == ANSWER_WANTS_GOLD) result = Ask_For_Incentive(result);
        if (result == ANSWER_ACCEPTS) Set_Treaty(PLAYER_HUMAN, diplomacy_wizard, TREATY_WIZARD_PACT);
        message = MESSAGE_AGREES_TO_WIZARD_PACT;
        break;
    case PROPOSE_ALLIANCE:
        if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] > 50)
            result = Roll_Proposal_Acceptance(125, INTEREST_TREATY);
        else result = ANSWER_REFUSES;
        if (result == ANSWER_WANTS_SPELL || result == ANSWER_WANTS_GOLD) result = Ask_For_Incentive(result);
        if (result == ANSWER_ACCEPTS) Set_Treaty(PLAYER_HUMAN, diplomacy_wizard, TREATY_ALLIANCE);
        message = MESSAGE_AGREES_TO_ALLIANCE;
        break;
    case PROPOSE_PEACE:
        /* BUG: a wizard weighs a Peace Treaty by its treaty interest, not its peace interest: the
           peace interest a spell given as tribute raises does not help it accept, and proposing uses
           up the treaty interest a Wizard Pact or Alliance needs. Roll_Proposal_Acceptance is passed
           INTEREST_TREATY where INTEREST_PEACE is meant; nothing passes that. Fixed in CP 1.60
           (W377DIPL). */
        result = Roll_Proposal_Acceptance(60, INTEREST_TREATY);
        if (result == ANSWER_WANTS_SPELL || result == ANSWER_WANTS_GOLD) result = Ask_For_Incentive(result);
        if (result == ANSWER_ACCEPTS) Make_Peace_Treaty(PLAYER_HUMAN, diplomacy_wizard);
        Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
        Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
        message = MESSAGE_AGREES_TO_PEACE;
        break;
    case PROPOSE_WAR:
        war_target = Choose_Diplomacy_Target_Wizard(0);
        result = ANSWER_WANTS_GOLD;
        message = MESSAGE_GOES_TO_WAR;
        if (war_target != 0) {
            if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] == TREATY_ALLIANCE &&
                wizard_records[PLAYER_HUMAN].treaty[war_target] == TREATY_WAR) {
                /* an ally asked to join the player's own war */
                if (Roll_Die(8) < 5) result = ANSWER_ACCEPTS;
                else result = ANSWER_WANTS_GOLD;
            } else {
                /* BUG: a wizard is no harder to talk into war on a wizard it has a Wizard Pact or
                   Alliance with than on one it has no treaty with. The term for diplomacy_wizard's
                   treaty with war_target, 30 a treaty level plus 150, is worked out into unused_treaty_bonus, but
                   Roll_Proposal_Acceptance is passed the relations plus 150 instead. Fixed in
                   CP 1.60 (IW042). */
                unused_treaty_bonus = wizard_records[diplomacy_wizard].treaty[war_target] * 30 + 150;
                result = Roll_Proposal_Acceptance(wizard_records[diplomacy_wizard].relations[war_target] +
                    150, INTEREST_TREATY);
            }
            if (result == ANSWER_WANTS_SPELL || result == ANSWER_WANTS_GOLD) result = Ask_For_Incentive(result);
            if (result == ANSWER_ACCEPTS) Declare_War(diplomacy_wizard, war_target);
            message = MESSAGE_GOES_TO_WAR;
        } else choice = -1;
        break;
    case PROPOSE_BREAK_ALLIANCE:
        requested_target = Choose_Diplomacy_Target_Wizard(1);
        if (requested_target != 0) {
            if (wizard_records[diplomacy_wizard].relations[PLAYER_HUMAN] > 24) {
                result =
                    Roll_Proposal_Acceptance(wizard_records[diplomacy_wizard].relations[requested_target] +
                    175, INTEREST_TREATY);
                if (result == ANSWER_WANTS_SPELL || result == ANSWER_WANTS_GOLD) result = Ask_For_Incentive(result);
                if (result == ANSWER_ACCEPTS) Break_Treaty(diplomacy_wizard, requested_target);
            } else result = ANSWER_WANTS_GOLD;
            message = MESSAGE_BREAKS_ALLIANCE;
        } else choice = -1;
        break;
    case PROPOSE_FORGET_IT:
        choice = -1;
        break;
    }
    /* ANSWER_PLAYER_DECLINES here: the player turned down the wizard's asking price, which needs no reply */
    if (choice != -1 && result != ANSWER_PLAYER_DECLINES) Show_Diplomacy_Reply(message, result);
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
    Set_Text_Background_Color(0xBB);
    /* LATENT BUG: the list of wizards would open with a later wizard, or Forget It, highlighted
       instead of the first if the leftover stack value in choice fell within the list: choice is
       never set before Run_List_Menu reads it as the highlighted entry. But it always holds the 11
       (highlight_arg1) that Propose_Treaty's own Run_List_Menu call just before leaves there, past
       the list's four entries at most, so Run_List_Menu highlights the first. */
    choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, 0, 15, 11, 0, 0, 0, -1);
    if (choice == -1) return 0;
    if (choice == num_wizards) return 0;
    if (break_alliance == 0) return war_target_list[choice];
    else return ally_list[choice];
}

/*
 * Shows diplomacy_wizard's reply message (DIPLOMSG) until the player clicks. For a proposal's reply a
 * refusal shows instead a stored reply, the broken-treaty rebuke or the plain refusal; an acceptance
 * may instead, 1 time in 4, show MESSAGE_THANKS_FOR_SPELL, naming the
 * last spell the player gave the wizard as tribute (in reply_spell).
 * Changed in CP 1.60 (W059DIPL): the broken-treaty rebuke shows 1 time in 2 instead of 1 in 4.
 * Changed in CP 1.60 (W594DIPL): a refusal always shows the wizard's stored reply when it has one,
 * naming its city.
 */
void far Show_Diplomacy_Reply(int message, int result)
{
    int done, unused_click_area;
    int reply, is_proposal_reply;

    reply = message;
    is_proposal_reply = 0;
    if (reply == MESSAGE_NOT_INTERESTED) is_proposal_reply = 1;
    if (reply >= MESSAGE_REFUSES_OVER_BROKEN_TREATY && reply <= MESSAGE_REFUSES_OVER_EXPANSION) is_proposal_reply = 1;
    if (reply >= MESSAGE_AGREES_TO_WIZARD_PACT && reply <= MESSAGE_GOES_TO_WAR) is_proposal_reply = 1;
    cur_message = reply;
    if (is_proposal_reply == 1) {
        switch (result) {
        case ANSWER_REFUSES:
        case ANSWER_WANTS_SPELL:
        case ANSWER_WANTS_GOLD:
            if (wizard_records[PLAYER_HUMAN].reply_message[diplomacy_wizard] != MESSAGE_NONE && Roll_Die(2) == 1) {
                cur_message = wizard_records[PLAYER_HUMAN].reply_message[diplomacy_wizard];
                wizard_records[PLAYER_HUMAN].reply_message[diplomacy_wizard] = MESSAGE_NONE;
            } else if (wizard_records[PLAYER_HUMAN].broken_treaty[diplomacy_wizard] != TREATY_NONE &&
                Roll_Die(4) == 1) {
                wizard_records[PLAYER_HUMAN].broken_treaty[diplomacy_wizard] = TREATY_NONE;
                cur_message = MESSAGE_REFUSES_OVER_BROKEN_TREATY;
            } else cur_message = MESSAGE_NOT_INTERESTED;
            break;
        case ANSWER_ACCEPTS:
            if (Roll_Die(4) == 1 && wizard_records[PLAYER_HUMAN].tribute_spell[diplomacy_wizard] != SPELL_NONE) {
                reply_spell = wizard_records[PLAYER_HUMAN].tribute_spell[diplomacy_wizard];
                wizard_records[PLAYER_HUMAN].tribute_spell[diplomacy_wizard] = SPELL_NONE;
                cur_message = MESSAGE_THANKS_FOR_SPELL;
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
    unused_click_area = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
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

/*
 * diplomacy_wizard, not quite won over by the player's proposal (acceptance, from
 * Roll_Proposal_Acceptance), asks for a spell or gold as an incentive and takes it if the player
 * agrees. Returns ANSWER_ACCEPTS if the player pays, ANSWER_PLAYER_DECLINES for Forget It,
 * ANSWER_REFUSES if the player has nothing to offer.
 * Changed in CP 1.60 (W664FIX): the wizard asks for any spell the player can give, not only one
 * costing it at least the turn number to research.
 */
int far Ask_For_Incentive(int acceptance)
{
    register int gold, has_spell;
    int spell, choice, unused, asks_gold, height;
    char text[80], name[30];

    unused = 0;
    gold = ((Roll_Die(8) + Roll_Die(8)) * game_turn / 25) * 25;
    if (gold > wizard_records[PLAYER_HUMAN].gold) gold = 0;
    List_Exchange_Spells_And_Costs(0, diplomacy_wizard, game_turn);
    /* LATENT BUG: a wizard would never ask for a spell as its incentive, only for gold. has_spell
       is never set to true, so with a spell to ask for it keeps what the caller left in its
       register, and a caller that left 0 there would set this off; the only caller,
       Propose_Treaty, leaves a value that is not 0, so the wizard asks for a spell as meant.
       Fixed in CP 1.60 (W660DIPL). */
    if (num_tradable_spells > 0) spell = tradable_spells[0];
    else has_spell = 0;
    if (!gold && !has_spell) return ANSWER_REFUSES;
    if ((has_spell && acceptance == ANSWER_WANTS_SPELL) || !gold) {  /* a spell for the poorer answer */
        Far_String_Copy(name, 0, spell_data[spell].name);  /* the name opens the record */
        strcpy(text, name);
        strcat(text, " spell");
        asks_gold = 0;
    } else {
        itoa(gold, text, 10);
        strcat(text, " gold");
        asks_gold = 1;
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
    Set_Font(4, 4);  /* the reply screen's font, to measure the message the menu goes under */
    Set_Text_Shadow_Color(0);
    Set_Text_Background_Color(0xBB);
    Set_Font_Line_Spacing(1);
    height = Get_Wrapped_Text_Height(245, message_text, 0);
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(0xBB);
    /* Agree or Forget It */
    choice = Run_List_Menu(38, height + 142, 245, "", agree_options[0], 12, &choice, 0, 15, 11, 0, 0, 0, -1);
    if (choice == -1 || choice == 1) return ANSWER_PLAYER_DECLINES;
    if (!asks_gold) Learn_Diplomacy_Spell(diplomacy_wizard, spell);
    else {
        wizard_records[PLAYER_HUMAN].gold -= gold;
        Add_Gold(diplomacy_wizard, gold);
    }
    return ANSWER_ACCEPTS;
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
    Set_Text_Background_Color(0xBB);
    Set_Font_Line_Spacing(1);
    Draw_Wrapped_Text(38, 140, 245, message_text, ALIGN_LEFT);
}

/*
 * The player's Threaten/Break Treaty menu with diplomacy_wizard: breaks the Wizard Pact or Alliance,
 * or threatens to attack, which by the armies' strength and the wizard's mood may bring war or buy
 * some turns of peace with a spell or gold from the wizard; then shows its reply.
 * Changed in CP 1.60 (W086DIPL): a war the wizard declares after a threat opens with its reply to a
 * declaration of war instead of its own declaration.
 * Changed in CP 1.60 (W386DIPL): leaving the menu without acting no longer lowers the wizard's
 * interests by 100.
 * Changed in CP 1.60 (W604DIPL): the menu offers Break Treaty, for a pact or alliance, and Declare
 * War, for a wizard not at war, instead of Break Wizard Pact and Break Alliance.
 * Changed in CP 1.60 (W608DIPL): a threat the wizard gives in to without paying (under 110) brings
 * its 'I will withdraw my troops' reply, and each such outcome sets peace treaty turns both ways
 * (12-26 with a spell, else 12-18) instead of 6-20 one way, and ends its hostility.
 */
void far Threaten_Or_Break_Treaty(void)
{
    int choice, result, roll, gold;
    long wizard_cost, player_cost;
    int strength_modifier;
    int selectable[10];
    register int i, message;

    choice = 0;
    for (i = 0; i < 6; i++) selectable[i] = 1;
    strcpy(message_text, your_actions_prompt);
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] != TREATY_WIZARD_PACT)
        selectable[THREATEN_BREAK_PACT] = 0;
    if (wizard_records[PLAYER_HUMAN].treaty[diplomacy_wizard] != TREATY_ALLIANCE)
        selectable[THREATEN_BREAK_ALLIANCE] = 0;
    for (i = 0; i < 5; i++) strcpy(menu_options[i], threaten_menu_options[i]);
    *menu_options[5] = 0;
    Set_Font(1, 4, 3);
    Set_Text_Background_Color(0xBB);
    choice = Run_List_Menu(38, 142, 245, "", menu_options[0], 100, &choice, selectable, 15, 11, 0, 0, 0, -1);
    result = ANSWER_ACCEPTS;
    switch (choice) {
    case THREATEN_BREAK_PACT:
    case THREATEN_BREAK_ALLIANCE:
        Break_Treaty(PLAYER_HUMAN, diplomacy_wizard);
        message = MESSAGE_TREATY_BROKEN;
        choice = 0;
        break;
    case THREATEN_TO_ATTACK:
        choice = 0;
        /* LATENT BUG: a threat would bring whatever reply a leftover number names. On this early
           exit message is never set before Show_Diplomacy_Reply shows it; Fortress_Landmass_Unit_Costs
           fails only for the neutral player, which neither the human player nor diplomacy_wizard
           can be. Fixed in CP 1.60 (W060DIPL). */
        if (!Fortress_Landmass_Unit_Costs(human_player, diplomacy_wizard, &player_cost, &wizard_cost)) break;
        /* BUG: with a single Spearmen on a wizard's home continent, the player's threat to attack wins
           a spell from it if its own units there cost some 3300 to 6500 in all, where it should
           bring war; and a wizard as far outmatched by the player declares war. The ratio times 100
           passes 32767, at 327 to 1, and the (int) turns its sign. */
        if (wizard_cost > player_cost) {
            if (player_cost > 0) strength_modifier = -(int)(wizard_cost * 100 / player_cost) - 50;
            else strength_modifier = -100;
        } else {
            if (wizard_cost > 0) strength_modifier = (int)(player_cost * 100 / wizard_cost) - 50;
            else strength_modifier = 100;
        }
        roll = personality_relation_bonus[wizard_records[diplomacy_wizard].personality] +
            wizard_records[PLAYER_HUMAN].hidden_relations[diplomacy_wizard] + strength_modifier + Roll_Die(100) +
            Roll_Die(100);
        wizard_records[PLAYER_HUMAN].diplomacy_reaction[diplomacy_wizard] -= Roll_Die(5);
        wizard_records[PLAYER_HUMAN].threats[diplomacy_wizard] += 1;
        wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] -= Roll_Die(15);
        wizard_records[PLAYER_HUMAN].treaty_interest[diplomacy_wizard] = -120;
        if (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] < -MAX_RELATIONS)
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] = -MAX_RELATIONS;
        wizard_records[diplomacy_wizard].relations[PLAYER_HUMAN] =
            wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard];
        if (roll < 90) {
            if (roll < 0) {  /* the wizard declares war */
                Declare_War(PLAYER_HUMAN, diplomacy_wizard);
                message = MESSAGE_DECLARES_WAR;
            } else message = MESSAGE_IGNORES_THREAT;
        } else {
            message = MESSAGE_IGNORES_THREAT;
            if (roll >= 200) {  /* the wizard cedes a spell */
                List_Exchange_Spells_And_Costs(diplomacy_wizard, 0, 0);
                if (num_tradable_spells > 0) {
                    wizard_records[PLAYER_HUMAN].peace_turns[diplomacy_wizard] = Roll_Die(15) + 5;
                    message = MESSAGE_YIELDS_SPELL;
                    reply_spell = tradable_spells[0];
                    Learn_Diplomacy_Spell(PLAYER_HUMAN, reply_spell);
                }
            } else if (roll >= 90) {  /* always so here: the wizard pays gold */
                /* BUG: a wizard that buys off the player's threat with gold loses none of it. Its
                   treasury limits the gold, but only Add_Gold(human_player, gold) follows, and
                   wizard_records[diplomacy_wizard].gold is never lowered. Fixed in CP 1.60 (W387FIX). */
                gold = (long)(Roll_Die(8) + 2) * game_turn / 25 * 25;
                if (wizard_records[diplomacy_wizard].gold < gold) {
                    if (wizard_records[diplomacy_wizard].gold > 0) gold = wizard_records[diplomacy_wizard].gold / 4;
                    else gold = 0;
                }
                if (gold != 0) {
                    wizard_records[PLAYER_HUMAN].peace_turns[diplomacy_wizard] = Roll_Die(15) + 5;
                    Add_Gold(human_player, gold);
                    message = MESSAGE_YIELDS_GOLD;
                    reply_gold = gold;
                }
            }
        }
        break;
    }
    for (i = 0; i < 10; i++) Lower_Diplomacy_Interest(PLAYER_HUMAN, diplomacy_wizard);
    /* result is always ANSWER_ACCEPTS here */
    if (choice != -1 && result != ANSWER_PLAYER_DECLINES && choice != THREATEN_FORGET_IT)
        Show_Diplomacy_Reply(message, result);
}

/*
 * Plays the diplomacy wizard's Music for a diplomacy message's music_mode (DIPLOMSG): 0 or 1 its
 * first MUSIC piece, 2 its second, if Background Music is on; does nothing if that mode already plays.
 */
int far Play_Diplomacy_Music(int music_mode)
{
    if (music_mode == cur_music_mode) return 0;
    if (settings.background_music == 1) {
        switch (music_mode) {
        case 0:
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
    int x, y;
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
        if (appear_frame < PORTRAIT_FRAMES) {
            Set_Picture_Frame(portrait_appear_image, 0);
            for (i = 0; i <= appear_frame; i++) Draw_Picture(x, y, portrait_appear_image);
        } else {
            Set_Picture_Frame(mood_portrait_picture, 0);
            Draw_Picture(x, y, mood_portrait_picture);
            portrait_mood = 3;
        }
        break;
    case 2:
        if (appear_frame < PORTRAIT_FRAMES) {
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
 * it refuses to talk (no portrait), then loads the portrait pictures and message buffers.
 */
void far Load_Diplomacy_Screen(void)
{
    int unused_relation_level;
    int i;

    Fade_Music_And_Stop_Sound();
    Clear_Pictures_For_Diplomacy();
    Save_World_Data_Space();
    city_list = Segment_To_Far_Pointer(Allocate_First_Space_Block(world_data_space, 0x2CA));
    /* BUG: in talks with Merlin, Raven, Sharee, Freya or Kali, how the wizard takes a proposal or a
       threat depends on armies counted at random places, not on their fortress's landmass. Their
       two pieces of music are long enough to overwrite square_landmass, which
       Fortress_Landmass_Unit_Costs reads before Load_World_Data_Space puts it back. */
    wizard_music_1 = Append_LBX_Entry_To_Space("MUSIC",
        wizard_records[diplomacy_wizard].portrait * 2 + MUSIC_WIZARD_PLEASED, world_data_space);
    wizard_music_2 = Append_LBX_Entry_To_Space("MUSIC",
        wizard_records[diplomacy_wizard].portrait * 2 + MUSIC_WIZARD_ANGRY, world_data_space);
    unused_relation_level = (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] + 100) / 20;
    left_relation_images = Near_Allocate_First(NUM_RELATION_LEVELS * sizeof(int));
    right_relation_images = Near_Allocate_Next(NUM_RELATION_LEVELS * sizeof(int));
    diplomacy_background = Load_LBX_Entry_Into_Space("DIPLOMAC", 0, screen_space);
    for (i = 0; i < NUM_RELATION_LEVELS; i++)
        left_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 2, screen_space);
    for (i = 0; i < NUM_RELATION_LEVELS; i++)
        right_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 13, screen_space);
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Picture(0, 0, diplomacy_background);
    Draw_Relations_Images();
    Clear_Controls();
    Apply_Palette();
    Draw_Controls_And_Flip();
    Set_Draw_To_Back_Page();
    VGA_Fill_Rectangle(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 0);
    Draw_Picture(0, 0, diplomacy_background);
    Draw_Relations_Images();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    if (diplomacy_mode != DIPLOMACY_REFUSED) Play_Diplomacy_Opening_Animation();
    Load_Diplomacy_Pictures();
}

/* Allocates the diplomacy screen's text buffers and loads the diplomacy wizard's MOODWIZ portrait,
   its frame, its DIPLOMAC appearing animation and the Relations images; again after a spell is learned. */
void far Load_Diplomacy_Pictures(void)
{
    int appear_entry, unused_relation_level;
    int i;

    appear_entry = wizard_records[diplomacy_wizard].portrait + 24;
    unused_relation_level = (wizard_records[PLAYER_HUMAN].relations[diplomacy_wizard] + 100) / 20;
    message_text = Near_Allocate_First(220);
    message_cache = Near_Allocate_Next(220);
    for (i = 0; i < MAX_MENU_OPTIONS; i++) menu_options[i] = Near_Allocate_Next(100);
    for (i = 0; i < 6; i++) unused_diplomacy_texts[i] = Near_Allocate_Next(50);
    unused_diplomacy_buffer = Near_Allocate_Next(20);
    war_target_list = Near_Allocate_Next(20);
    ally_list = Near_Allocate_Next(20);
    left_relation_images = Near_Allocate_Next(NUM_RELATION_LEVELS * sizeof(int));
    right_relation_images = Near_Allocate_Next(NUM_RELATION_LEVELS * sizeof(int));
    mood_portrait_picture = Load_LBX_Entry_Into_Space("MOODWIZ", wizard_records[diplomacy_wizard].portrait,
        screen_space);
    portrait_frame_picture = Append_LBX_Entry_To_Space("BACKGRND", 18, screen_space);
    portrait_appear_image = Append_LBX_Entry_To_Space("DIPLOMAC", appear_entry, screen_space);
    for (i = 0; i < NUM_RELATION_LEVELS; i++)
        left_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 2, screen_space);
    for (i = 0; i < NUM_RELATION_LEVELS; i++)
        right_relation_images[i] = Append_LBX_Entry_To_Space("DIPLOMAC", i + 13, screen_space);
}

/* Draws the two images beside the portrait that show the diplomacy wizard's Relations toward the
   human player, -100 to 100 in eleven steps. */
void far Draw_Relations_Images(void)
{
    int level;

    level = (wizard_records[diplomacy_wizard].relations[PLAYER_HUMAN] + 100) / 20;
    Draw_Picture(64, 58, left_relation_images[level]);
    Draw_Picture(233, 58, right_relation_images[level]);
}

/* Plays the diplomacy wizard's five-frame DIPLOMAC opening animation in the portrait frame, three
   ticks a frame, after a six-tick pause; it replaces what screen_space held. */
void far Play_Diplomacy_Opening_Animation(void)
{
    int animation_entry, animation;
    int frame;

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
void far Unused_Diplomacy_Stub(void)
{
}

/* Sums the production cost of wizard's and fortress_wizard's units on the landmass of
   fortress_wizard's fortress into *wizard_cost and *fortress_wizard_cost; returns 0 if either is the
   neutral player.
   Changed in CP 1.60 (W449DIPL, W453DIPL): its bytes hold part of Propose_Treaty's new code. */
int far Fortress_Landmass_Unit_Costs(int wizard, int fortress_wizard, long *wizard_cost, long *fortress_wizard_cost)
{
    int landmass;
    int plane;
    int i;

    *wizard_cost = 0;
    *fortress_wizard_cost = 0;
    if (fortress_wizard == PLAYER_NEUTRAL || wizard == PLAYER_NEUTRAL) return 0;
    landmass = square_landmass[wizard_fortresses[fortress_wizard].plane]
        [wizard_fortresses[fortress_wizard].y][wizard_fortresses[fortress_wizard].x];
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
