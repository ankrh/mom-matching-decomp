/*
 * The magic screen: the power distribution among mana, research and skill, the other wizards and
 * their treaties, the active enchantments, and the alchemy panel that converts gold and mana.
 */
#include "GLOBALS.H"
int treaty_pictures[15]; /* MAGIC.LBX 60..74: banner * 3 + treaty - 1 */
int alchemy_ratio; /* gold or mana per point converted: 2, 1 with Alchemy */
int summoning_circle_city; /* city_list index, -1 if none */
int opponent_wizards[MAX_OPPONENTS]; /* -2 no wizard, -1 not contacted, else the wizard's index;
                            Run_Target_Wizard_Screen keeps its portraits' controls here */
int num_opponent_wizards;
int alchemy_screen_control;
int unused_alchemy_panel_control;
int alchemy_direction_control;
int alchemy_ok_control;
int alchemy_cancel_control;
int alchemy_frame; /* 0..7 */
int alchemy_slider; /* 3..53; the amount is (alchemy_slider - 3) / 50 of the reserve */
int alchemy_amount; /* gold or mana given, at most 999 */
int alchemy_y;
int alchemy_x;
int alchemy_picture_buf;
int num_enchantment_controls;
int *opponent_controls;
int *enchantment_controls;
int more_control;
int show_more; /* 1 when more enchantments are active than fit */
int first_shown_enchantment;
int num_active_enchantments;
char *active_enchantment_owners;
int *active_enchantment_spells;
int alchemy_control;
int magic_ok_control;
int prev_mana_slider;
int prev_research_slider;
int prev_skill_slider;
int mana_lock_control;
int research_lock_control;
int skill_lock_control;
int mana_slider; /* half the percent of power, 0..50 */
int research_slider; /* half the percent of power, 0..50 */
int skill_slider; /* half the percent of power, 0..50 */
int alchemy_gold_to_mana = 1; /* 1 gold to mana, 0 mana to gold */

/* Runs the magic screen until OK or Escape (back to the main screen) or a click on a contacted wizard
   (on to diplomacy): the power locks, alchemy, cancelling an enchantment, the mirror, "More..." and the
   typed cheats RVL (Nature Awareness) and PWR. */
void far Run_Magic_Screen(void)
{
    register int i;
    int input;
    int quit;               /* 0 on, -1 OK or Escape, 2 diplomacy */
    signed char *enchantments;
    int redraw;             /* 1 skips drawing the screen this time round */
    int unused_x_key;              /* added, but nothing tests for it */
    int left, top, right, bottom;
    int escape_key;
    int destin_key;         /* the typed cheat keys stay added; the other controls follow them */
    int reveal_key;
    int power_key;

    Clear_Help_Regions();
    Set_Magic_Screen_Help();
    redraw = 0;
    for (i = 0; i < MAX_OPPONENTS; i++) {
        help_regions[i].help_entry = HELP_ON_WIZARD_GEM;
        help_regions[i + 10].help_entry = HELP_NONE;
    }
    num_opponent_wizards = 0;
    for (i = 1; i < num_players; i++) {
        opponent_wizards[num_opponent_wizards] = OPPONENT_DEFEATED;
        help_regions[num_opponent_wizards].help_entry = HELP_ON_SHATTERED_GEM;
        help_regions[num_opponent_wizards + 10].help_entry = HELP_NONE;
        if (wizard_fortresses[i].active == 1) {
            opponent_wizards[num_opponent_wizards] = OPPONENT_NOT_MET;
            help_regions[num_opponent_wizards].help_entry = HELP_ON_WIZARD_GEM;
        }
        if (wizard_fortresses[i].active == 1 && wizard_records[human_player].contacted[i] == 1) {
            opponent_wizards[num_opponent_wizards] = i;
            help_regions[num_opponent_wizards].help_entry = HELP_NONE;
            help_regions[num_opponent_wizards + 10].help_entry = HELP_ON_RELATIONS;
        }
        num_opponent_wizards++;
    }
    Load_Magic_Screen();
    skill_slider = wizard_records[PLAYER_HUMAN].skill_percent / 2;
    research_slider = wizard_records[PLAYER_HUMAN].research_percent / 2;
    mana_slider = 50 - skill_slider - research_slider;
    prev_skill_slider = skill_slider;
    prev_research_slider = research_slider;
    prev_mana_slider = mana_slider;
    Compute_Wizards_Power();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Magic_Screen, 1);
    first_shown_enchantment = 0;
    List_Active_Enchantments();
    show_more = 0;
    if (num_active_enchantments > MAGIC_SCREEN_ENCHANTMENTS) show_more = 1;
    summoning_circle_city = Find_Summoning_Circle_City(human_player);
    Set_Input_Delay(1);
    quit = 0;
    reveal_key = Add_Key_String("RVL");
    power_key = Add_Key_String("PWR");
    destin_key = Add_Key_String("DESTIN");
    while (quit == 0) {
        Mark_Time();
        Clear_Controls_After(destin_key);
        Add_Magic_Screen_Controls();
        unused_x_key = Add_Hotkey("X");
        escape_key = Add_Hotkey(HOTKEY_ESC);
        input = Get_Input();
        if (input == reveal_key) {
            Apply_Nature_Awareness();
            redraw = 1;
        }
        if (input == power_key) {
            Power_Cheat();
            redraw = 1;
        }
        if (input == destin_key) {  /* a note to the testers */
            Show_Alt_Warning("Write it up, give me a save game.");
            Set_Redraw_Routine(Draw_Magic_Screen, 1);
            Clear_Help_Regions();
            Set_Magic_Screen_Help();
            redraw = 1;
        }
        if (input == mana_lock_control) {
            Play_Click_Sound();
            mana_locked = !mana_locked;
        }
        if (input == skill_lock_control) {
            Play_Click_Sound();
            skill_locked = !skill_locked;
        }
        if (input == research_lock_control) {
            Play_Click_Sound();
            research_locked = !research_locked;
        }
        if (input == magic_ok_control || input == escape_key) {
            Play_Click_Sound();
            quit = -1;
        }
        for (i = 0; i < num_enchantment_controls; i++) {
            if (enchantment_controls[i] == input && active_enchantment_owners[i + first_shown_enchantment]
                == human_player) {
                Play_Click_Sound();
                strcpy(text_buf, "Do you wish to cancel your \002");
                Far_String_Copy(text_part_buf, 0,
                    spell_data[active_enchantment_spells[i + first_shown_enchantment]].name);
                strcat(text_buf, text_part_buf);
                strcat(text_buf, "\001 spell.");
                if (Show_Confirm_Box(text_buf) == 1) {
                    enchantments = wizard_records[PLAYER_HUMAN].enchantments;
                    enchantments[spell_data[active_enchantment_spells[i + first_shown_enchantment]].effect.w] = 0;
                    if (spell_data[active_enchantment_spells[i + first_shown_enchantment]].effect.w
                        == GLOBAL_NATURE_AWARENESS)
                        Update_Visible_Squares();
                    if (spell_data[active_enchantment_spells[i + first_shown_enchantment]].effect.w == GLOBAL_TIME_STOP)
                        time_stop_player = 0;
                    first_shown_enchantment = 0;
                    List_Active_Enchantments();
                    show_more = 0;
                    if (num_active_enchantments > MAGIC_SCREEN_ENCHANTMENTS) show_more = 1;
                }
                Set_Redraw_Routine(Draw_Magic_Screen, 1);
                Clear_Help_Regions();
                Set_Magic_Screen_Help();
                redraw = 1;
                Clear_Controls();
                reveal_key = Add_Key_String("RVL");
                power_key = Add_Key_String("PWR");
                destin_key = Add_Key_String("DESTIN");
                break;
            }
        }
        if (input == alchemy_control) {
            Play_Click_Sound();
            Run_Alchemy_Panel(80, 60);
            Set_Redraw_Routine(Draw_Magic_Screen, 1);
            Load_Magic_Screen();
            List_Active_Enchantments();
            redraw = 1;
            if (mana_income + wizard_records[PLAYER_HUMAN].mana > wizard_records[PLAYER_HUMAN].skill)
                casting_limit = wizard_records[PLAYER_HUMAN].skill;
            else if (mana_income + wizard_records[PLAYER_HUMAN].mana > 0)
                casting_limit = mana_income + wizard_records[PLAYER_HUMAN].mana;
            else
                casting_limit = 0;
            Clear_Help_Regions();
            Set_Magic_Screen_Help();
            screen_transition = TRANSITION_DISSOLVE;
            Clear_Controls();
            reveal_key = Add_Key_String("RVL");
            power_key = Add_Key_String("PWR");
            destin_key = Add_Key_String("DESTIN");
            redraw = 1;
        }
        /* a right click (the control negated) on a contacted wizard's portrait opens their mirror */
        for (i = 0; i < num_opponent_wizards; i++) {
            if (-opponent_controls[i] == input && opponent_wizards[i] > 0) {
                Play_Click_Sound();
                left = i * 77 + 29;
                top = 10;
                right = left + 30;
                bottom = top + 30;
                Run_Mirror_Screen(opponent_wizards[i], left, top, right, bottom);
                Load_Magic_Screen();
                List_Active_Enchantments();
                Set_Redraw_Routine(Draw_Magic_Screen, 1);
                Clear_Help_Regions();
                Set_Magic_Screen_Help();
                Clear_Controls();
                reveal_key = Add_Key_String("RVL");
                power_key = Add_Key_String("PWR");
                destin_key = Add_Key_String("DESTIN");
                redraw = 1;
                break;
            }
        }
        /* a left click on one opens diplomacy with them, unless the player is banished */
        for (i = 0; i < num_opponent_wizards; i++) {
            if (opponent_controls[i] == input && opponent_wizards[i] > 0) {
                if (wizard_records[human_player].casting_spell == SPELL_SPELL_OF_RETURN) {
                    Show_Alt_Warning("You may not contact other wizards while you are banished.");
                } else {
                    Play_Click_Sound();
                    diplomacy_wizard = opponent_wizards[i];
                    cur_screen = SCREEN_DIPLOMACY;
                    quit = 2;
                }
                break;
            }
        }
        if (abs(input) == more_control) {
            Play_Click_Sound();
            first_shown_enchantment += MAGIC_SCREEN_ENCHANTMENTS;
            if (first_shown_enchantment >= num_active_enchantments) first_shown_enchantment = 0;
            redraw = 1;
        }
        if (quit == 0 && redraw == 0) {
            Draw_Magic_Screen();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
        redraw = 0;
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
    cur_screen = SCREEN_MAIN;
    if (quit == 2) cur_screen = SCREEN_DIPLOMACY;
}

/* Draws the magic screen: first keeps the power distribution at 100% after a slider moved (a locked
   staff stays, the others make up the difference), then the staves, incomes, wizards and enchantments.
   Changed in CP 1.60 (IW030): the skill points shown include Archmage's bonus of half again. */
void far Draw_Magic_Screen(void)
{
    int delta;
    register int i;
    int half;
    int mana_points, skill_points, research_points, other, relation;
    char font_colors[6];
    char banner_colors[NUM_BANNERS];
    int column, treaty, treaty_x, treaty_y;

    banner_colors[0] = 0xAC;
    banner_colors[1] = 0xD8;
    banner_colors[2] = 0x7B;
    banner_colors[3] = 0xC9;
    banner_colors[4] = 0xD3;
    /* no wizard met yet: help on the gem, none on relations and treaties */
    for (i = 0; i < MAX_OPPONENTS; i++) {
        help_regions[i].help_entry = HELP_ON_WIZARD_GEM;
        help_regions[i + 10].help_entry = HELP_NONE;
        help_regions[i + 43].help_entry = HELP_NONE;
    }
    column = 0;
    for (i = 1; i < num_players; i++) {
        help_regions[column].help_entry = HELP_ON_SHATTERED_GEM;
        help_regions[column + 10].help_entry = HELP_NONE;
        if (wizard_fortresses[i].active == 1)
            help_regions[column].help_entry = HELP_ON_WIZARD_GEM;
        if (wizard_fortresses[i].active == 1 && wizard_records[human_player].contacted[i] == 1) {
            help_regions[column].help_entry = HELP_NONE;
            help_regions[column + 10].help_entry = HELP_ON_RELATIONS;
        }
        column++;
    }
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, magic_background_picture);
    Set_Picture_Frame(magic_ok_button_picture, 0);
    Draw_Picture(291, 181, magic_ok_button_picture);
    Set_Picture_Frame(magic_alchemy_button_picture, 0);
    Draw_Picture(232, 181, magic_alchemy_button_picture);
    /* a locked staff does not move */
    if (prev_skill_slider != skill_slider && skill_locked) skill_slider = prev_skill_slider;
    if (prev_research_slider != research_slider && research_locked) research_slider = prev_research_slider;
    if (prev_mana_slider != mana_slider && mana_locked) mana_slider = prev_mana_slider;
    /* The moved staff's change is taken by the one other staff that is not locked, or shared by both; what a staff at
       0 cannot give, the other gives, or else the moved staff goes back. */
    if (prev_skill_slider != skill_slider) {
        delta = prev_skill_slider - skill_slider;
        if (research_locked + mana_locked == 2) skill_slider = prev_skill_slider;
        else if (research_locked && !mana_locked) {
            if (mana_slider + delta < 0) {
                skill_slider = prev_skill_slider + mana_slider;
                mana_slider = 0;
            } else mana_slider += delta;
        } else if (mana_locked && !research_locked) {
            if (research_slider + delta < 0) {
                skill_slider = prev_skill_slider + research_slider;
                research_slider = 0;
            } else research_slider += delta;
        } else {
            skill_slider += delta % 2;
            half = delta / 2;
            delta = half;
            if (research_slider + half < 0) {
                delta += research_slider + half;
                research_slider = 0;
            } else research_slider += half;
            if (mana_slider + delta < 0) {
                research_slider += mana_slider + delta;
                mana_slider = 0;
            } else mana_slider += delta;
        }
    } else if (prev_research_slider != research_slider) {
        delta = prev_research_slider - research_slider;
        if (skill_locked + mana_locked == 2) research_slider = prev_research_slider;
        else if (skill_locked && !mana_locked) {
            if (mana_slider + delta < 0) {
                research_slider = prev_research_slider + mana_slider;
                mana_slider = 0;
            } else mana_slider += delta;
        } else if (mana_locked && !skill_locked) {
            if (skill_slider + delta < 0) {
                research_slider = prev_research_slider + skill_slider;
                skill_slider = 0;
            } else skill_slider += delta;
        } else {
            research_slider += delta % 2;
            half = delta / 2;
            delta = half;
            if (skill_slider + half < 0) {
                delta += skill_slider + half;
                skill_slider = 0;
            } else skill_slider += half;
            if (mana_slider + delta < 0) {
                skill_slider += mana_slider + delta;
                mana_slider = 0;
            } else mana_slider += delta;
        }
    } else if (prev_mana_slider != mana_slider) {
        delta = prev_mana_slider - mana_slider;
        if (research_locked + skill_locked == 2) mana_slider = prev_mana_slider;
        else if (research_locked && !skill_locked) {
            if (skill_slider + delta < 0) {
                mana_slider = prev_mana_slider + skill_slider;
                skill_slider = 0;
            } else skill_slider += delta;
        } else if (skill_locked && !research_locked) {
            if (research_slider + delta < 0) {
                mana_slider = prev_mana_slider + research_slider;
                research_slider = 0;
            } else research_slider += delta;
        } else {
            mana_slider += delta % 2;
            half = delta / 2;
            delta = half;
            if (research_slider + half < 0) {
                delta += research_slider + half;
                research_slider = 0;
            } else research_slider += half;
            if (skill_slider + delta < 0) {
                research_slider += skill_slider + delta;
                skill_slider = 0;
            } else skill_slider += delta;
        }
    }
    prev_mana_slider = mana_slider;
    prev_research_slider = research_slider;
    prev_skill_slider = skill_slider;
    if (prev_mana_slider < 0) prev_mana_slider = 0;
    if (prev_research_slider < 0) prev_research_slider = 0;
    if (prev_skill_slider < 0) prev_skill_slider = 0;
    /* each staff: empty above its slider's height, full below it */
    Set_Window(0, 79, SCREEN_WIDTH - 1, 152 - mana_slider);
    Draw_Clipped_Picture(29, 83, mana_staff_empty_picture);
    Set_Window(0, 152 - mana_slider, SCREEN_WIDTH - 1, 166);
    if (mana_locked) Draw_Picture(27, 81, mana_staff_locked_picture);
    Draw_Clipped_Picture(32, 102, mana_staff_full_picture);
    Set_Window(0, 79, SCREEN_WIDTH - 1, 152 - research_slider);
    Draw_Clipped_Picture(75, 85, research_staff_empty_picture);
    Set_Window(0, 152 - research_slider, SCREEN_WIDTH - 1, 166);
    if (research_locked) Draw_Picture(74, 81, research_staff_locked_picture);
    Draw_Clipped_Picture(79, 102, research_staff_full_picture);
    Set_Window(0, 79, SCREEN_WIDTH - 1, 152 - skill_slider);
    Draw_Clipped_Picture(122, 83, skill_staff_empty_picture);
    Set_Window(0, 152 - skill_slider, SCREEN_WIDTH - 1, 166);
    if (skill_locked) Draw_Picture(121, 81, skill_staff_locked_picture);
    Draw_Clipped_Picture(126, 102, skill_staff_full_picture);
    Reset_Window();
    /* the staves are 50 pixels high, so a pixel is 2%: just opening the screen turns a new game's 33% mana,
       34% research and 33% skill into 34%, 34% and 32% */
    wizard_records[PLAYER_HUMAN].mana_percent = mana_slider * 2;
    wizard_records[PLAYER_HUMAN].research_percent = research_slider * 2;
    wizard_records[PLAYER_HUMAN].skill_percent = skill_slider * 2;
    Mana_Research_Skill_Income(&mana_points, &research_points, &skill_points, PLAYER_HUMAN);
    Set_Font_Style_Shadow_Down(2, 3, 0, 0);
    Set_Text_Shadow_Color(0x13);
    Set_Text_Background_Color(0xB9);
    itoa(mana_points, text_buf, 10);
    strcat(text_buf, " MP");
    Draw_String_Right(54, 160, text_buf);
    if (wizard_records[human_player].researching_spell == SPELL_NONE)
        Draw_String(67, 160, "No Spell");
    else {
        itoa(research_points, text_buf, 10);
        strcat(text_buf, " RP");
        Draw_String_Right(101, 160, text_buf);
    }
    itoa(skill_points, text_buf, 10);
    strcat(text_buf, " SP");
    Draw_String_Right(148, 160, text_buf);
    Set_Font_Style_Shadow_Down(1, 3, 0, 0);
    Set_Text_Shadow_Color(0xF0);
    Set_Text_Background_Color(0xE4);
    Set_Font_Space_Width(1);
    Draw_String(5, 177, "Casting Skill:");
    itoa(Calculate_Wizard_Skill(human_player) + Hero_Caster_Skill_Bonus(human_player), text_buf, 10);
    strcat(text_buf, "(");
    itoa(Calculate_Wizard_Skill(human_player), text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, ")");
    Draw_String_Right(90, 177, text_buf);
    Draw_String(5, 185, "Magic Reserve:");
    if (wizard_records[PLAYER_HUMAN].mana > 19999) {
        Set_Font_Style_Shadow_Down(0, 3, 0, 0);
        Set_Text_Shadow_Color(0xF0);
        Set_Text_Background_Color(0xE4);
        Set_Font_Space_Width(1);
    }
    Draw_Number_Right(90, 185, wizard_records[PLAYER_HUMAN].mana);
    Set_Font_Style_Shadow_Down(1, 3, 0, 0);
    Set_Text_Shadow_Color(0xF0);
    Set_Text_Background_Color(0xE4);
    Set_Font_Space_Width(1);
    Draw_String(5, 193, "Power Base:");
    Draw_Number_Right(90, 193, wizard_records[PLAYER_HUMAN].power);
    Draw_String(100, 177, "Casting:");
    Draw_Far_String(156, 177, spell_data[wizard_records[human_player].casting_spell].name);
    Draw_String(100, 185, "Researching:");
    /* BUG: when the player finds the spell being researched in a fallen wizard's ruins, the magic
       screen, until the turn ends, shows RP for it and garbage as its name, a crash by CP 1.60's
       account. Learn_Spell makes researching_spell negative and Take_Fallen_Wizard_Spells calls no
       Replace_Known_Research_Spell, so this reads spell_data[-spell], whose far offset wraps to
       0x10000 - 36 * spell, past the table's end. Fixed in CP 1.60 (W483FIX). */
    Draw_Far_String(156, 185, spell_data[wizard_records[human_player].researching_spell].name);
    Draw_String(100, 193, "Summon To:");
    if (summoning_circle_city == -1)
        Draw_String(156, 193, "None");
    else
        Draw_Far_String(156, 193, city_list[summoning_circle_city].name);
    Set_Text_Shadow_Color(0);
    /* the other wizards' gems, their relations and their treaties, with the player and with each other */
    for (i = 0; i < MAX_OPPONENTS; i++)
        Draw_Picture(i * 77 + 24, 4, wizard_gem_picture);
    treaty_x = 68;
    for (i = 0; i < num_opponent_wizards; i++) {
        treaty_y = 2;
        Set_Font(0, 3, 0, 0);
        Set_Text_Background_Color(0xE4);
        switch (opponent_wizards[i]) {
        case OPPONENT_DEFEATED:
            Draw_Picture(i * 77 + 23, 3, defeated_wizard_gem_picture);
            break;
        case OPPONENT_NOT_MET:
            Draw_Picture(i * 77 + 24, 4, wizard_gem_picture);
            break;
        default:
            Draw_Picture(i * 77 + 24, 4, wizard_portrait_pictures[i]);
            relation = (wizard_records[opponent_wizards[i]].relations[human_player] + 100) / 20;
            Draw_String_Centered(i * 77 + 45, 53, relation_treaty_names[relation]);
            treaty = wizard_records[opponent_wizards[i]].treaty[human_player];
            if (treaty > TREATY_NONE) {
                if (treaty > TREATY_ALLIANCE) treaty = TREATY_WAR;
                treaty--;
                Draw_Picture(treaty_x, treaty_y, treaty_pictures[wizard_records[human_player].banner * 3 + treaty]);
                help_regions[i + 43].help_entry = HELP_ON_TREATIES;
                treaty_y += 12;
            }
            for (other = 0; other < num_opponent_wizards; other++) {
                if (other != i && opponent_wizards[other] > OPPONENT_NOT_MET) {
                    treaty = wizard_records[opponent_wizards[i]].treaty[opponent_wizards[other]];
                    if (treaty > TREATY_NONE) {
                        if (treaty > TREATY_ALLIANCE) treaty = TREATY_WAR;
                        treaty--;
                        Draw_Picture(treaty_x, treaty_y,
                            treaty_pictures[wizard_records[opponent_wizards[other]].banner * 3 + treaty]);
                        help_regions[i + 43].help_entry = HELP_ON_TREATIES;
                        treaty_y += 12;
                    }
                }
            }
            /* Detect Magic shows what each wizard is casting */
            if (wizard_records[human_player].enchantments[GLOBAL_DETECT_MAGIC]) {
                font_colors[0] = 0xB6;
                font_colors[1] = 0xB1;
                Set_Font_Colors(0, font_colors);
                Set_Font_Style_Outline(0, COLOR_SET_CUSTOM, 0, 0);
                Set_Text_Background_Color(0xB6);
                Set_Text_Shadow_Color(1);
                Draw_Far_String_Centered(i * 77 + 45, 4,
                    spell_data[wizard_records[opponent_wizards[i]].casting_spell].name);
            }
            break;
        }
        treaty_x += 77;
    }
    /* the Enchantments in force, in their casters' banner colors: one column of up to 9, or two columns of smaller
       print */
    help_regions[9].help_entry = HELP_ON_GLOBAL_ENCHANTMENTS;
    if (num_active_enchantments > 0) help_regions[9].help_entry = HELP_NONE;
    if (num_active_enchantments < 10) {
        for (i = 0; i < num_active_enchantments; i++) {
            help_regions[i + 16].help_entry = HELP_NONE;
            font_colors[0] =
                banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[1] =
                banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[2] =
                banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[3] =
                banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[4] =
                banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[5] =
                banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            Set_Font_Colors(2, font_colors);
            Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
            Set_Text_Shadow_Color(0x13);
            Set_Text_Background_Color(0xB9);
            Draw_Far_String(171, i * 10 + 80, spell_data[active_enchantment_spells[i + first_shown_enchantment]].name);
            help_regions[i + 16].help_entry = active_enchantment_spells[i + first_shown_enchantment];
        }
    } else {
        for (i = 0; i < MAGIC_SCREEN_ENCHANTMENTS; i++) help_regions[i + 25].help_entry = HELP_NONE;
        for (i = 0; i < num_enchantment_controls; i++) {
            if (active_enchantment_spells[i + first_shown_enchantment] > SPELL_NONE) {
                font_colors[0] =
                    banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[1] =
                    banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[2] =
                    banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[3] =
                    banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[4] =
                    banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[5] =
                    banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                Set_Font_Colors(0, font_colors);
                Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
                Set_Text_Shadow_Color(0x13);
                Set_Text_Background_Color(0xB9);
                Draw_Far_String(i % 2 * 69 + 171, i / 2 * 9 + 81,
                    spell_data[active_enchantment_spells[i + first_shown_enchantment]].name);
                help_regions[i + 25].help_entry = active_enchantment_spells[i + first_shown_enchantment];
            }
        }
    }
    Set_Font(0, 13, 0, 0);
    Set_Text_Background_Color(0xB9);
    if (show_more == 1) Draw_String(286, 163, "More...");
}

/* Adds the magic screen's controls: the mana, research and skill staff sliders and their lock areas, OK
   and Alchemy, each wizard's portrait, each enchantment listed (two columns of up to 18 from 10 on), "More...". */
void far Add_Magic_Screen_Controls(void)
{
    register int i;
    int x;
    int y;

    Add_Slider_Control(32, 102, 0, 50, 0, 50, 5, 50, &mana_slider, "M", -1);
    Add_Slider_Control(79, 102, 0, 50, 0, 50, 5, 50, &research_slider, "R", -1);
    Add_Slider_Control(126, 102, 0, 50, 0, 50, 5, 50, &skill_slider, "S", -1);
    magic_ok_control = Add_Button(291, 181, "", magic_ok_button_picture, "O", -1);
    alchemy_control = Add_Button(232, 181, "", magic_alchemy_button_picture, "A", -1);
    mana_lock_control = Add_Click_Area(28, 82, 41, 101, "", -1);
    research_lock_control = Add_Click_Area(75, 82, 88, 101, "", -1);
    skill_lock_control = Add_Click_Area(122, 82, 135, 101, "", -1);
    for (i = 0; i < num_opponent_wizards; i++) {
        x = i * 77 + 29;
        y = 10;
        opponent_controls[i] = Add_Click_Area(x, y, x + 30, y + 32, "", -1);
    }
    num_enchantment_controls = 0;
    x = 169;
    y = 80;
    if (num_active_enchantments < 10) {
        num_enchantment_controls = num_active_enchantments;
        for (i = 0; i < num_active_enchantments; i++)
            enchantment_controls[i] = Add_Click_Area(x, i * 10 + y, x + 120, i * 10 + y + 9, "", -1);
    } else {
        num_enchantment_controls = num_active_enchantments - first_shown_enchantment;
        if (num_enchantment_controls > MAGIC_SCREEN_ENCHANTMENTS)
            num_enchantment_controls = MAGIC_SCREEN_ENCHANTMENTS;
        for (i = 0; i < num_enchantment_controls; i++)
            enchantment_controls[i] = Add_Click_Area(i % 2 * 70 + x, i / 2 * 9 + y,
                i % 2 * 70 + x + 63, i / 2 * 9 + y + 6, "", -1);
    }
    more_control = NO_CONTROL;
    if (show_more == 1) more_control = Add_Click_Area(286, 163, 307, 169, "", -1);
}

/* Lists every wizard's active global enchantments, wizard by wizard, for the magic screen and the Disjunction
   screen: each one's spell in active_enchantment_spells, its wizard in active_enchantment_owners, the count in
   num_active_enchantments. */
void far List_Active_Enchantments(void)
{
    int enchantment, spell;
    int player;
    unsigned char *enchantments;

    num_active_enchantments = 0;
    for (player = 0; player < NUM_PLAYERS; player++) {
        enchantments = (unsigned char *)wizard_records[player].enchantments;
        for (enchantment = 0; enchantment < NUM_GLOBAL_ENCHANTMENTS; enchantment++) {
            if ((int)enchantments[enchantment] > 0) {
                /* the global enchantment spell whose effect is this enchantment's index */
                for (spell = SPELL_NONE; spell < NUM_SPELLS; spell++) {
                    if (spell_data[spell].effect.w == enchantment
                        && spell_data[spell].type == SPELL_TYPE_GLOBAL_ENCHANTMENT) {
                        active_enchantment_spells[num_active_enchantments] = spell;
                        break;
                    }
                }
                active_enchantment_owners[num_active_enchantments] = player;
                num_active_enchantments++;
            }
        }
    }
}

/* Sets up the magic screen: allocates its text, enchantment list and control buffers, and loads its
   MAGIC.LBX pictures (background, buttons, gems, staves, locks, treaties) and each known wizard's LILWIZ portrait. */
void far Load_Magic_Screen(void)
{
    int i;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(30);
    /* BUG: with more than 96 global enchantments active, the magic screen shows some in the wrong
       wizard's colors and offers to cancel rivals' enchantments as the player's own. These buffers hold
       only 96, though five wizards of 24 each can hold 120; past 96, List_Active_Enchantments writes the
       later spells over the first ones' active_enchantment_owners and the later owners over
       enchantment_controls. */
    active_enchantment_spells = Near_Allocate_Next(MAX_LISTED_ENCHANTMENTS * sizeof(int));
    active_enchantment_owners = Near_Allocate_Next(MAX_LISTED_ENCHANTMENTS);
    enchantment_controls = Near_Allocate_Next(20 * sizeof(int));
    opponent_controls = Near_Allocate_Next(6 * sizeof(int));
    for (i = 0; i < MAX_LISTED_ENCHANTMENTS; i++) {
        active_enchantment_spells[i] = SPELL_NONE;
        active_enchantment_owners[i] = -1;
    }
    magic_background_picture = Load_LBX_Entry_Into_Space("MAGIC", 0, screen_space);
    magic_alchemy_button_picture = Append_LBX_Entry_To_Space("MAGIC", 13, screen_space);
    magic_ok_button_picture = Append_LBX_Entry_To_Space("MAGIC", 14, screen_space);
    for (i = 0; i < num_opponent_wizards; i++) {
        wizard_portrait_pictures[i] = 0;
        if (opponent_wizards[i] > OPPONENT_NOT_MET)
            wizard_portrait_pictures[i] = Append_LBX_Entry_To_Space("LILWIZ",
                wizard_records[opponent_wizards[i]].portrait * 5
                + wizard_records[opponent_wizards[i]].banner, screen_space);
    }
    wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 6, screen_space);
    defeated_wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 51, screen_space);
    mana_staff_empty_picture = Append_LBX_Entry_To_Space("MAGIC", 7, screen_space);
    mana_staff_full_picture = Append_LBX_Entry_To_Space("MAGIC", 8, screen_space);
    research_staff_empty_picture = Append_LBX_Entry_To_Space("MAGIC", 9, screen_space);
    research_staff_full_picture = Append_LBX_Entry_To_Space("MAGIC", 10, screen_space);
    skill_staff_empty_picture = Append_LBX_Entry_To_Space("MAGIC", 11, screen_space);
    skill_staff_full_picture = Append_LBX_Entry_To_Space("MAGIC", 12, screen_space);
    mana_staff_locked_picture = Append_LBX_Entry_To_Space("MAGIC", 15, screen_space);
    research_staff_locked_picture = Append_LBX_Entry_To_Space("MAGIC", 16, screen_space);
    skill_staff_locked_picture = Append_LBX_Entry_To_Space("MAGIC", 17, screen_space);
    for (i = 0; i < 15; i++)
        treaty_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 60, screen_space);
}

/* Runs the alchemy panel at (x, y) over the current screen: the player picks how much gold or mana to
   convert, and which way; OK converts it at 2 to 1, or 1 to 1 with the Alchemy retort. */
void far Run_Alchemy_Panel(int x, int y)
{
    register int input;
    int done;
    int escape_key;

    alchemy_x = x;
    alchemy_y = y;
    alchemy_frame = 0;
    alchemy_amount = 0;
    alchemy_slider = 3;
    Clear_Help_Regions();
    Set_Redraw_Routine(Draw_Alchemy_Panel, 1);
    Set_Alchemy_Help();
    alchemy_picture_buf = Allocate_First_Space_Block(screen_space, 0x28);
    alchemy_panel_picture = Append_LBX_Entry_To_Space("MAGIC", 52, screen_space);
    alchemy_cancel_button_picture = Append_LBX_Entry_To_Space("MAGIC", 53, screen_space);
    alchemy_ok_button_picture = Append_LBX_Entry_To_Space("MAGIC", 54, screen_space);
    alchemy_to_mana_button_picture = Append_LBX_Entry_To_Space("MAGIC", 56, screen_space);
    alchemy_to_gold_button_picture = Append_LBX_Entry_To_Space("MAGIC", 55, screen_space);
    alchemy_bar_picture = Append_LBX_Entry_To_Space("MAGIC", 57, screen_space);
    alchemy_slider_picture = Append_LBX_Entry_To_Space("MAGIC", 58, screen_space);
    alchemy_mana_to_gold_picture = Append_LBX_Entry_To_Space("MAGIC", 59, screen_space);
    alchemy_ratio = 2;
    if (wizard_records[human_player].alchemy == 1) alchemy_ratio = 1;
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Show_Back_Page();
    Set_Input_Delay(1);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        Add_Alchemy_Panel_Controls();
        escape_key = Add_Hotkey(HOTKEY_ESC);
        input = Get_Input();
        if (input == alchemy_cancel_control || input == alchemy_screen_control || input == escape_key) {
            Play_Click_Sound();
            done = 1;
        }
        if (input == alchemy_ok_control) {
            Play_Click_Sound();
            done = 1;
            if (alchemy_gold_to_mana == 1) {
                wizard_records[PLAYER_HUMAN].gold = wizard_records[PLAYER_HUMAN].gold - alchemy_amount;
                Add_Mana(human_player, alchemy_amount / alchemy_ratio);
            } else {
                Add_Gold(human_player, alchemy_amount / alchemy_ratio);
                wizard_records[PLAYER_HUMAN].mana = wizard_records[PLAYER_HUMAN].mana - alchemy_amount;
            }
        }
        if (input == alchemy_direction_control) {
            Play_Click_Sound();
            alchemy_gold_to_mana = !alchemy_gold_to_mana;
        }
        if (!done) {
            Restore_Back_Page_From_Page_2();
            Draw_Alchemy_Panel();
            Show_Back_Page();
            Wait_Ticks_After_Mark(2);
        }
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Clear_Help_Regions();
}

/* Draws the alchemy panel: the gold or mana the slider gives (its share of all the wizard has, at most
   999), what it turns into, and the bar flowing the conversion's way, one frame further on each call.
   Changed in CP 1.60 (W046FEAT): the Alchemy panel converts up to 10,000 at once instead of 999. */
void far Draw_Alchemy_Panel(void)
{
    char font_colors[6];
    long divisor;  /* the slider's 50 steps give all the gold or mana, or 999 when that is more */

    font_colors[0] = 0xC0;
    font_colors[1] = 0xB3;
    Set_Draw_To_Back_Page();
    if (alchemy_gold_to_mana == 1)
        alchemy_frame = (alchemy_frame + 1) % 8;
    else
        alchemy_frame = (alchemy_frame + 7) % 8;
    Draw_Picture(alchemy_x - 5, alchemy_y, alchemy_panel_picture);
    Set_Font_Colors(1, font_colors);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0, 0);
    if (alchemy_gold_to_mana == 1) {
        if (wizard_records[PLAYER_HUMAN].gold <= 1) {
            Set_Font_Style_Shadow_Down(4, 2, 0, 0);
            alchemy_slider = 3;
        }
    } else {
        Draw_Picture(alchemy_x + 7, alchemy_y + 10, alchemy_mana_to_gold_picture);
        if (wizard_records[PLAYER_HUMAN].mana <= 1) {
            Set_Font_Style_Shadow_Down(4, 2, 0, 0);
            alchemy_slider = 3;
        }
    }
    Set_Font(1, COLOR_SET_CUSTOM, 0, 0);
    if (alchemy_gold_to_mana == 1) {
        divisor = 50;
        if ((int)(wizard_records[PLAYER_HUMAN].gold * 50L / divisor) > 999)
            divisor = (int)(wizard_records[PLAYER_HUMAN].gold * 50L / 999);
        alchemy_amount = (int)((alchemy_slider - 3L) * wizard_records[PLAYER_HUMAN].gold / divisor);
        if (alchemy_amount > 999) alchemy_amount = 999;
        Draw_Number_Right(alchemy_x + 28, alchemy_y + 26, alchemy_amount);
        Draw_String_Right(alchemy_x + 40, alchemy_y + 26, "GP");
        Draw_Number_Right(alchemy_x + 130, alchemy_y + 26, alchemy_amount / alchemy_ratio);
    } else {
        divisor = 50;
        if ((int)(wizard_records[PLAYER_HUMAN].mana * 50L / divisor) > 999)
            divisor = (int)(wizard_records[PLAYER_HUMAN].mana * 50L / 999);
        alchemy_amount = (int)((alchemy_slider - 3L) * wizard_records[PLAYER_HUMAN].mana / divisor);
        if (alchemy_amount > 999) alchemy_amount = 999;
        Draw_Number_Right(alchemy_x + 28, alchemy_y + 26, alchemy_amount / alchemy_ratio);
        Draw_String_Right(alchemy_x + 40, alchemy_y + 26, "GP");
        Draw_Number_Right(alchemy_x + 130, alchemy_y + 26, alchemy_amount);
    }
    Draw_String_Right(alchemy_x + 142, alchemy_y + 26, "PP");
    Draw_Picture_To_Bitmap(alchemy_bar_picture, alchemy_picture_buf);
    if (alchemy_gold_to_mana == 0) Flip_Bitmap_Horizontally(alchemy_picture_buf);
    Set_Window(alchemy_x + 50, 0, alchemy_x + alchemy_slider + 50, SCREEN_HEIGHT - 1);
    Draw_Bitmap_Clipped(alchemy_x + alchemy_frame + 50, alchemy_y + 25, alchemy_picture_buf);
    Draw_Bitmap_Clipped(alchemy_x + alchemy_frame + 2, alchemy_y + 25, alchemy_picture_buf);
    Reset_Window();
    Draw_Picture(alchemy_x + alchemy_slider + 47, alchemy_y + 25, alchemy_slider_picture);
}

/* Adds the alchemy panel's controls: its slider, Cancel, OK, the gold/mana direction button, the panel
   and the whole screen around it (a click there cancels). */
void far Add_Alchemy_Panel_Controls(void)
{
    Add_Slider_Control(alchemy_x + 50, alchemy_y + 25, 0, 55, 3, 53, 55, 7, &alchemy_slider, "A", -1);
    alchemy_cancel_control = Add_Button(alchemy_x + 13, alchemy_y + 39, "", alchemy_cancel_button_picture, "C", -1);
    alchemy_ok_control = Add_Button(alchemy_x + 96, alchemy_y + 39, "", alchemy_ok_button_picture, "O", -1);
    if (alchemy_gold_to_mana == 1)
        alchemy_direction_control = Add_Button(alchemy_x + 66, alchemy_y + 39, "",
            alchemy_to_mana_button_picture, " ", -1);
    else
        alchemy_direction_control = Add_Button(alchemy_x + 66, alchemy_y + 39, "",
            alchemy_to_gold_button_picture, " ", -1);
    unused_alchemy_panel_control = Add_Click_Area(alchemy_x, alchemy_y, alchemy_x + 157, alchemy_y + 65, "", -1);
    alchemy_screen_control = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
}
