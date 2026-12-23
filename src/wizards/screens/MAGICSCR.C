/*
 * The magic screen: the power distribution among mana, research and skill, the other wizards and
 * their treaties, the active enchantments, and the alchemy panel that converts gold and mana.
 */
#include "GLOBALS.H"
int treaty_pictures[15]; /* MAGIC.LBX 60..74: banner * 3 + treaty - 1 */
int alchemy_ratio; /* gold or mana per point converted: 2, 1 with Alchemy */
int summoning_circle_city; /* city_list index, -1 if none */
int opponent_wizards[4]; /* -2 no wizard, -1 not contacted, else the wizard's index; Run_Target_Wizard_Screen keeps its portraits' controls here */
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
int show_more; /* 1 when over 18 enchantments are active */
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
    register int input;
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
    for (i = 0; i < 4; i++) {
        help_regions[i].help_entry = 0x106;
        help_regions[i + 10].help_entry = -1;
    }
    num_opponent_wizards = 0;
    for (i = 1; i < num_players; i++) {
        opponent_wizards[num_opponent_wizards] = -2;
        help_regions[num_opponent_wizards].help_entry = 0x107;
        help_regions[num_opponent_wizards + 10].help_entry = -1;
        if (wizard_fortresses[i].active == 1) {
            opponent_wizards[num_opponent_wizards] = -1;
            help_regions[num_opponent_wizards].help_entry = 0x106;
        }
        if (wizard_fortresses[i].active == 1 && wizard_records[human_player].contacted[i] == 1) {
            opponent_wizards[num_opponent_wizards] = i;
            help_regions[num_opponent_wizards].help_entry = -1;
            help_regions[num_opponent_wizards + 10].help_entry = 0x10f;
        }
        num_opponent_wizards++;
    }
    Load_Magic_Screen();
    skill_slider = wizard_records[0].skill_percent / 2;
    research_slider = wizard_records[0].research_percent / 2;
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
    if (num_active_enchantments > 18) show_more = 1;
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
        escape_key = Add_Hotkey("\033");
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
            if (enchantment_controls[i] == input && active_enchantment_owners[i + first_shown_enchantment] == human_player) {
                Play_Click_Sound();
                strcpy(text_buf, "Do you wish to cancel your \002");
                Far_String_Copy(text_part_buf, 0, &spell_data[active_enchantment_spells[i + first_shown_enchantment]]);
                strcat(text_buf, text_part_buf);
                strcat(text_buf, "\001 spell.");
                if (Show_Confirm_Box(text_buf) == 1) {
                    enchantments = wizard_records[0].enchantments;
                    enchantments[spell_data[active_enchantment_spells[i + first_shown_enchantment]].effect.w] = 0;
                    /* Nature Awareness */
                    if (spell_data[active_enchantment_spells[i + first_shown_enchantment]].effect.w == 7) Update_Visible_Squares();
                    /* Time Stop */
                    if (spell_data[active_enchantment_spells[i + first_shown_enchantment]].effect.w == 6) time_stop_player = 0;
                    first_shown_enchantment = 0;
                    List_Active_Enchantments();
                    show_more = 0;
                    if (num_active_enchantments > 18) show_more = 1;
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
            Run_Alchemy_Panel(0x50, 0x3c);
            Set_Redraw_Routine(Draw_Magic_Screen, 1);
            Load_Magic_Screen();
            List_Active_Enchantments();
            redraw = 1;
            if (mana_income + wizard_records[0].mana > wizard_records[0].skill)
                casting_limit = wizard_records[0].skill;
            else if (mana_income + wizard_records[0].mana > 0)
                casting_limit = mana_income + wizard_records[0].mana;
            else
                casting_limit = 0;
            Clear_Help_Regions();
            Set_Magic_Screen_Help();
            screen_transition = 3;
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
                left = i * 0x4d + 0x1d;
                top = 10;
                right = left + 0x1e;
                bottom = top + 0x1e;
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
                    cur_screen = 15;
                    quit = 2;
                }
                break;
            }
        }
        if (abs(input) == more_control) {
            Play_Click_Sound();
            first_shown_enchantment += 18;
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
    cur_screen = 5;
    if (quit == 2) cur_screen = 15;
}

/* Draws the magic screen: first keeps the power distribution at 100% after a slider moved (a locked
   staff stays, the others make up the difference), then the staves, incomes, wizards and enchantments.
   Changed in CP 1.60 (IW030): the skill points shown include Archmage's bonus of half again. */
void far Draw_Magic_Screen(void)
{
    register int delta;
    register int i;
    int half;
    int mana_points, skill_points, research_points, other, relation;
    char font_colors[6];
    char banner_colors[5];
    int column, treaty, treaty_x, treaty_y;

    banner_colors[0] = 0xac;
    banner_colors[1] = 0xd8;
    banner_colors[2] = 0x7b;
    banner_colors[3] = 0xc9;
    banner_colors[4] = 0xd3;
    for (i = 0; i < 4; i++) {
        help_regions[i].help_entry = 0x106;
        help_regions[i + 10].help_entry = -1;
        help_regions[i + 43].help_entry = -1;
    }
    column = 0;
    for (i = 1; i < num_players; i++) {
        help_regions[column].help_entry = 0x107;
        help_regions[column + 10].help_entry = -1;
        if (wizard_fortresses[i].active == 1)
            help_regions[column].help_entry = 0x106;
        if (wizard_fortresses[i].active == 1 && wizard_records[human_player].contacted[i] == 1) {
            help_regions[column].help_entry = -1;
            help_regions[column + 10].help_entry = 0x10f;
        }
        column++;
    }
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, magic_background_picture);
    Set_Picture_Frame(magic_ok_button_picture, 0);
    Draw_Picture(0x123, 0xb5, magic_ok_button_picture);
    Set_Picture_Frame(magic_alchemy_button_picture, 0);
    Draw_Picture(0xe8, 0xb5, magic_alchemy_button_picture);
    if (prev_skill_slider != skill_slider && skill_locked) skill_slider = prev_skill_slider;
    if (prev_research_slider != research_slider && research_locked) research_slider = prev_research_slider;
    if (prev_mana_slider != mana_slider && mana_locked) mana_slider = prev_mana_slider;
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
    Set_Window(0, 0x4f, 0x13f, 0x98 - mana_slider);
    Draw_Clipped_Picture(0x1d, 0x53, mana_staff_empty_picture);
    Set_Window(0, 0x98 - mana_slider, 0x13f, 0xa6);
    if (mana_locked) Draw_Picture(0x1b, 0x51, mana_staff_locked_picture);
    Draw_Clipped_Picture(0x20, 0x66, mana_staff_full_picture);
    Set_Window(0, 0x4f, 0x13f, 0x98 - research_slider);
    Draw_Clipped_Picture(0x4b, 0x55, research_staff_empty_picture);
    Set_Window(0, 0x98 - research_slider, 0x13f, 0xa6);
    if (research_locked) Draw_Picture(0x4a, 0x51, research_staff_locked_picture);
    Draw_Clipped_Picture(0x4f, 0x66, research_staff_full_picture);
    Set_Window(0, 0x4f, 0x13f, 0x98 - skill_slider);
    Draw_Clipped_Picture(0x7a, 0x53, skill_staff_empty_picture);
    Set_Window(0, 0x98 - skill_slider, 0x13f, 0xa6);
    if (skill_locked) Draw_Picture(0x79, 0x51, skill_staff_locked_picture);
    Draw_Clipped_Picture(0x7e, 0x66, skill_staff_full_picture);
    Reset_Window();
    wizard_records[0].mana_percent = mana_slider * 2;
    wizard_records[0].research_percent = research_slider * 2;
    wizard_records[0].skill_percent = skill_slider * 2;
    Mana_Research_Skill_Income(&mana_points, &research_points, &skill_points, 0);
    Set_Font_Style_Shadow_Down(2, 3, 0, 0);
    Set_Text_Shadow_Color(0x13);
    Set_Text_Background_Color(0xb9);
    itoa(mana_points, text_buf, 10);
    strcat(text_buf, " MP");
    Draw_String_Right(0x36, 0xa0, text_buf);
    if (wizard_records[human_player].researching_spell == SPELL_NONE)
        Draw_String(0x43, 0xa0, "No Spell");
    else {
        itoa(research_points, text_buf, 10);
        strcat(text_buf, " RP");
        Draw_String_Right(0x65, 0xa0, text_buf);
    }
    itoa(skill_points, text_buf, 10);
    strcat(text_buf, " SP");
    Draw_String_Right(0x94, 0xa0, text_buf);
    Set_Font_Style_Shadow_Down(1, 3, 0, 0);
    Set_Text_Shadow_Color(0xf0);
    Set_Text_Background_Color(0xe4);
    Set_Font_Space_Width(1);
    Draw_String(5, 0xb1, "Casting Skill:");
    itoa(Calculate_Wizard_Skill(human_player) + Hero_Caster_Skill_Bonus(human_player), text_buf, 10);
    strcat(text_buf, "(");
    itoa(Calculate_Wizard_Skill(human_player), text_part_buf, 10);
    strcat(text_buf, text_part_buf);
    strcat(text_buf, ")");
    Draw_String_Right(0x5a, 0xb1, text_buf);
    Draw_String(5, 0xb9, "Magic Reserve:");
    if (wizard_records[0].mana > 19999) {
        Set_Font_Style_Shadow_Down(0, 3, 0, 0);
        Set_Text_Shadow_Color(0xf0);
        Set_Text_Background_Color(0xe4);
        Set_Font_Space_Width(1);
    }
    Draw_Number_Right(0x5a, 0xb9, wizard_records[0].mana);
    Set_Font_Style_Shadow_Down(1, 3, 0, 0);
    Set_Text_Shadow_Color(0xf0);
    Set_Text_Background_Color(0xe4);
    Set_Font_Space_Width(1);
    Draw_String(5, 0xc1, "Power Base:");
    Draw_Number_Right(0x5a, 0xc1, wizard_records[0].power);
    Draw_String(0x64, 0xb1, "Casting:");
    Draw_Far_String(0x9c, 0xb1, &spell_data[wizard_records[human_player].casting_spell]);
    Draw_String(0x64, 0xb9, "Researching:");
    /* BUG: when the player finds the spell being researched in a fallen wizard's ruins, the magic
       screen, until the turn ends, shows RP for it and garbage as its name, a crash by CP 1.60's
       account. Learn_Spell makes researching_spell negative and Take_Fallen_Wizard_Spells calls no
       Replace_Known_Research_Spell, so this reads spell_data[-spell], whose far offset wraps to
       0x10000 - 36 * spell, past the table's end. Fixed in CP 1.60 (W483FIX). */
    Draw_Far_String(0x9c, 0xb9, &spell_data[wizard_records[human_player].researching_spell]);
    Draw_String(0x64, 0xc1, "Summon To:");
    if (summoning_circle_city == -1)
        Draw_String(0x9c, 0xc1, "None");
    else
        Draw_Far_String(0x9c, 0xc1, &city_list[summoning_circle_city]);
    Set_Text_Shadow_Color(0);
    for (i = 0; i < 4; i++)
        Draw_Picture(i * 0x4d + 0x18, 4, wizard_gem_picture);
    treaty_x = 0x44;
    for (i = 0; i < num_opponent_wizards; i++) {
        treaty_y = 2;
        Set_Font(0, 3, 0, 0);
        Set_Text_Background_Color(0xe4);
        switch (opponent_wizards[i]) {
        case -2:
            Draw_Picture(i * 0x4d + 0x17, 3, defeated_wizard_gem_picture);
            break;
        case -1:
            Draw_Picture(i * 0x4d + 0x18, 4, wizard_gem_picture);
            break;
        default:
            Draw_Picture(i * 0x4d + 0x18, 4, wizard_portrait_pictures[i]);
            relation = (wizard_records[opponent_wizards[i]].relations[human_player] + 100) / 20;
            Draw_String_Centered(i * 0x4d + 0x2d, 0x35, relation_treaty_names[relation]);
            treaty = wizard_records[opponent_wizards[i]].treaty[human_player];
            if (treaty > 0) {
                if (treaty > 2) treaty = 3;
                treaty--;
                Draw_Picture(treaty_x, treaty_y, treaty_pictures[wizard_records[human_player].banner * 3 + treaty]);
                help_regions[i + 43].help_entry = 0x2f4;
                treaty_y += 12;
            }
            for (other = 0; other < num_opponent_wizards; other++) {
                if (other != i && opponent_wizards[other] > -1) {
                    treaty = wizard_records[opponent_wizards[i]].treaty[opponent_wizards[other]];
                    if (treaty > 0) {
                        if (treaty > 2) treaty = 3;
                        treaty--;
                        Draw_Picture(treaty_x, treaty_y, treaty_pictures[wizard_records[opponent_wizards[other]].banner * 3 + treaty]);
                        help_regions[i + 43].help_entry = 0x2f4;
                        treaty_y += 12;
                    }
                }
            }
            /* Detect Magic shows what each wizard is casting */
            if (wizard_records[human_player].enchantments[22]) {
                font_colors[0] = 0xb6;
                font_colors[1] = 0xb1;
                Set_Font_Colors(0, font_colors);
                Set_Font_Style_Outline(0, 15, 0, 0);
                Set_Text_Background_Color(0xb6);
                Set_Text_Shadow_Color(1);
                Draw_Far_String_Centered(i * 0x4d + 0x2d, 4,
                    &spell_data[wizard_records[opponent_wizards[i]].casting_spell]);
            }
            break;
        }
        treaty_x += 0x4d;
    }
    help_regions[9].help_entry = 0x10e;
    if (num_active_enchantments > 0) help_regions[9].help_entry = -1;
    if (num_active_enchantments < 10) {
        for (i = 0; i < num_active_enchantments; i++) {
            help_regions[i + 16].help_entry = -1;
            font_colors[0] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[1] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[2] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[3] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[4] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            font_colors[5] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
            Set_Font_Colors(2, font_colors);
            Set_Font_Style_Shadow_Down(2, 15, 0, 0);
            Set_Text_Shadow_Color(0x13);
            Set_Text_Background_Color(0xb9);
            Draw_Far_String(0xab, i * 10 + 0x50, &spell_data[active_enchantment_spells[i + first_shown_enchantment]]);
            help_regions[i + 16].help_entry = active_enchantment_spells[i + first_shown_enchantment];
        }
    } else {
        for (i = 0; i < 18; i++) help_regions[i + 25].help_entry = -1;
        for (i = 0; i < num_enchantment_controls; i++) {
            if (active_enchantment_spells[i + first_shown_enchantment] > SPELL_NONE) {
                font_colors[0] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[1] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[2] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[3] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[4] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                font_colors[5] = banner_colors[wizard_records[active_enchantment_owners[i + first_shown_enchantment]].banner];
                Set_Font_Colors(0, font_colors);
                Set_Font_Style_Shadow_Down(0, 15, 0, 0);
                Set_Text_Shadow_Color(0x13);
                Set_Text_Background_Color(0xb9);
                Draw_Far_String(i % 2 * 0x45 + 0xab, i / 2 * 9 + 0x51,
                    &spell_data[active_enchantment_spells[i + first_shown_enchantment]]);
                help_regions[i + 25].help_entry = active_enchantment_spells[i + first_shown_enchantment];
            }
        }
    }
    Set_Font(0, 13, 0, 0);
    Set_Text_Background_Color(0xb9);
    if (show_more == 1) Draw_String(0x11e, 0xa3, "More...");
}

/* Adds the magic screen's controls: the mana, research and skill staff sliders and their lock areas, OK
   and Alchemy, each wizard's portrait, each enchantment listed (two columns of up to 18 from 10 on), "More...". */
void far Add_Magic_Screen_Controls(void)
{
    register int i;
    register int x;
    int y;

    /* "PWR" + 2 is "R" and "RVL" + 3 is "": the data holds no string of their own for them */
    Add_Slider_Control(0x20, 0x66, 0, 0x32, 0, 0x32, 5, 0x32, &mana_slider, "M", -1);
    Add_Slider_Control(0x4f, 0x66, 0, 0x32, 0, 0x32, 5, 0x32, &research_slider, "PWR" + 2, -1);
    Add_Slider_Control(0x7e, 0x66, 0, 0x32, 0, 0x32, 5, 0x32, &skill_slider, "S", -1);
    magic_ok_control = Add_Button(0x123, 0xb5, "RVL" + 3, magic_ok_button_picture, "O", -1);
    alchemy_control = Add_Button(0xe8, 0xb5, "RVL" + 3, magic_alchemy_button_picture, "A", -1);
    mana_lock_control = Add_Click_Area(0x1c, 0x52, 0x29, 0x65, "RVL" + 3, -1);
    research_lock_control = Add_Click_Area(0x4b, 0x52, 0x58, 0x65, "RVL" + 3, -1);
    skill_lock_control = Add_Click_Area(0x7a, 0x52, 0x87, 0x65, "RVL" + 3, -1);
    for (i = 0; i < num_opponent_wizards; i++) {
        x = i * 0x4d + 0x1d;
        y = 10;
        opponent_controls[i] = Add_Click_Area(x, y, x + 0x1e, y + 0x20, "RVL" + 3, -1);
    }
    num_enchantment_controls = 0;
    x = 0xa9;
    y = 0x50;
    if (num_active_enchantments < 10) {
        num_enchantment_controls = num_active_enchantments;
        for (i = 0; i < num_active_enchantments; i++)
            enchantment_controls[i] = Add_Click_Area(x, i * 10 + y, x + 0x78, i * 10 + y + 9, "RVL" + 3, -1);
    } else {
        num_enchantment_controls = num_active_enchantments - first_shown_enchantment;
        if (num_enchantment_controls > 18) num_enchantment_controls = 18;
        for (i = 0; i < num_enchantment_controls; i++)
            enchantment_controls[i] = Add_Click_Area(i % 2 * 0x46 + x, i / 2 * 9 + y,
                i % 2 * 0x46 + x + 0x3f, i / 2 * 9 + y + 6, "RVL" + 3, -1);
    }
    more_control = -1000;
    if (show_more == 1) more_control = Add_Click_Area(0x11e, 0xa3, 0x133, 0xa9, "RVL" + 3, -1);
}

/* Lists every wizard's active global enchantments, wizard by wizard, for the magic screen and the Disjunction
   screen: each one's spell in active_enchantment_spells, its wizard in active_enchantment_owners, the count in
   num_active_enchantments. */
void far List_Active_Enchantments(void)
{
    register int enchantment, spell;
    int player;
    unsigned char *enchantments;

    num_active_enchantments = 0;
    for (player = 0; player < 6; player++) {
        enchantments = (unsigned char *)wizard_records[player].enchantments;
        for (enchantment = 0; enchantment < 24; enchantment++) {
            if ((int)enchantments[enchantment] > 0) {  /* the original's bytes need the (int) */
                /* the global enchantment spell (type 9) whose effect is this enchantment's index */
                for (spell = SPELL_NONE; spell < 215; spell++) {
                    if (spell_data[spell].effect.w == enchantment && spell_data[spell].type == 9) {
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
    register int i;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(30);
    /* BUG: with more than 96 global enchantments active, the magic screen shows some in the wrong
       wizard's colours and offers to cancel rivals' enchantments as the player's own. These buffers hold
       only 96, though five wizards of 24 each can hold 120; past 96, List_Active_Enchantments writes the
       later spells over the first ones' active_enchantment_owners and the later owners over
       enchantment_controls. */
    active_enchantment_spells = Near_Allocate_Next(96 * sizeof(int));
    active_enchantment_owners = Near_Allocate_Next(96);
    enchantment_controls = Near_Allocate_Next(20 * sizeof(int));
    opponent_controls = Near_Allocate_Next(6 * sizeof(int));
    for (i = 0; i < 96; i++) {
        active_enchantment_spells[i] = SPELL_NONE;
        active_enchantment_owners[i] = -1;
    }
    magic_background_picture = Load_LBX_Entry_Into_Space("MAGIC", 0, screen_space);
    magic_alchemy_button_picture = Append_LBX_Entry_To_Space("MAGIC", 13, screen_space);
    magic_ok_button_picture = Append_LBX_Entry_To_Space("MAGIC", 14, screen_space);
    for (i = 0; i < num_opponent_wizards; i++) {
        wizard_portrait_pictures[i] = 0;
        if (opponent_wizards[i] > -1)
            wizard_portrait_pictures[i] = Append_LBX_Entry_To_Space("LILWIZ",
                wizard_records[opponent_wizards[i]].portrait * 5 + wizard_records[opponent_wizards[i]].banner, screen_space);
    }
    wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 6, screen_space);
    defeated_wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 0x33, screen_space);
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
        treaty_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 0x3c, screen_space);
}

/* Runs the alchemy panel at (x, y) over the current screen: the player picks how much gold or mana to
   convert, and which way; OK converts it at 2 to 1, or 1 to 1 with the Alchemy retort. */
void far Run_Alchemy_Panel(int x, int y)
{
    register int input;
    register int done;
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
    alchemy_panel_picture = Append_LBX_Entry_To_Space("MAGIC", 0x34, screen_space);
    alchemy_cancel_button_picture = Append_LBX_Entry_To_Space("MAGIC", 0x35, screen_space);
    alchemy_ok_button_picture = Append_LBX_Entry_To_Space("MAGIC", 0x36, screen_space);
    alchemy_to_mana_button_picture = Append_LBX_Entry_To_Space("MAGIC", 0x38, screen_space);
    alchemy_to_gold_button_picture = Append_LBX_Entry_To_Space("MAGIC", 0x37, screen_space);
    alchemy_bar_picture = Append_LBX_Entry_To_Space("MAGIC", 0x39, screen_space);
    alchemy_slider_picture = Append_LBX_Entry_To_Space("MAGIC", 0x3a, screen_space);
    alchemy_mana_to_gold_picture = Append_LBX_Entry_To_Space("MAGIC", 0x3b, screen_space);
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
        escape_key = Add_Hotkey("\033");
        input = Get_Input();
        if (input == alchemy_cancel_control || input == alchemy_screen_control || input == escape_key) {
            Play_Click_Sound();
            done = 1;
        }
        if (input == alchemy_ok_control) {
            Play_Click_Sound();
            done = 1;
            if (alchemy_gold_to_mana == 1) {
                wizard_records[0].gold = wizard_records[0].gold - alchemy_amount;
                Add_Mana(human_player, alchemy_amount / alchemy_ratio);
            } else {
                Add_Gold(human_player, alchemy_amount / alchemy_ratio);
                wizard_records[0].mana = wizard_records[0].mana - alchemy_amount;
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

    font_colors[0] = 0xc0;
    font_colors[1] = 0xb3;
    Set_Draw_To_Back_Page();
    if (alchemy_gold_to_mana == 1)
        alchemy_frame = (alchemy_frame + 1) % 8;
    else
        alchemy_frame = (alchemy_frame + 7) % 8;
    Draw_Picture(alchemy_x - 5, alchemy_y, alchemy_panel_picture);
    Set_Font_Colors(1, font_colors);
    Set_Text_Shadow_Color(0);
    Set_Font_Style_Shadow_Down(3, 15, 0, 0);
    if (alchemy_gold_to_mana == 1) {
        if (wizard_records[0].gold <= 1) {
            Set_Font_Style_Shadow_Down(4, 2, 0, 0);
            alchemy_slider = 3;
        }
    } else {
        Draw_Picture(alchemy_x + 7, alchemy_y + 10, alchemy_mana_to_gold_picture);
        if (wizard_records[0].mana <= 1) {
            Set_Font_Style_Shadow_Down(4, 2, 0, 0);
            alchemy_slider = 3;
        }
    }
    Set_Font(1, 15, 0, 0);
    if (alchemy_gold_to_mana == 1) {
        divisor = 50;
        if ((int)(wizard_records[0].gold * 50L / divisor) > 999)
            divisor = (int)(wizard_records[0].gold * 50L / 999);
        alchemy_amount = (int)((alchemy_slider - 3L) * wizard_records[0].gold / divisor);
        if (alchemy_amount > 999) alchemy_amount = 999;
        Draw_Number_Right(alchemy_x + 0x1c, alchemy_y + 0x1a, alchemy_amount);
        Draw_String_Right(alchemy_x + 0x28, alchemy_y + 0x1a, "GP");
        Draw_Number_Right(alchemy_x + 0x82, alchemy_y + 0x1a, alchemy_amount / alchemy_ratio);
    } else {
        divisor = 50;
        if ((int)(wizard_records[0].mana * 50L / divisor) > 999)
            divisor = (int)(wizard_records[0].mana * 50L / 999);
        alchemy_amount = (int)((alchemy_slider - 3L) * wizard_records[0].mana / divisor);
        if (alchemy_amount > 999) alchemy_amount = 999;
        Draw_Number_Right(alchemy_x + 0x1c, alchemy_y + 0x1a, alchemy_amount / alchemy_ratio);
        Draw_String_Right(alchemy_x + 0x28, alchemy_y + 0x1a, "GP");
        Draw_Number_Right(alchemy_x + 0x82, alchemy_y + 0x1a, alchemy_amount);
    }
    Draw_String_Right(alchemy_x + 0x8e, alchemy_y + 0x1a, "PP");
    Draw_Picture_To_Bitmap(alchemy_bar_picture, alchemy_picture_buf);
    if (alchemy_gold_to_mana == 0) Flip_Bitmap_Horizontally(alchemy_picture_buf);
    Set_Window(alchemy_x + 0x32, 0, alchemy_x + alchemy_slider + 0x32, 199);
    Draw_Bitmap_Clipped(alchemy_x + alchemy_frame + 0x32, alchemy_y + 0x19, alchemy_picture_buf);
    Draw_Bitmap_Clipped(alchemy_x + alchemy_frame + 2, alchemy_y + 0x19, alchemy_picture_buf);
    Reset_Window();
    Draw_Picture(alchemy_x + alchemy_slider + 0x2f, alchemy_y + 0x19, alchemy_slider_picture);
}

/* Adds the alchemy panel's controls: its slider, Cancel, OK, the gold/mana direction button, the panel
   and the whole screen around it (a click there cancels). "MAGIC" + 4 is "C", "RVL" + 3 is "": the data
   holds no string of their own for them. */
void far Add_Alchemy_Panel_Controls(void)
{
    Add_Slider_Control(alchemy_x + 0x32, alchemy_y + 0x19, 0, 0x37, 3, 0x35, 0x37, 7, &alchemy_slider, "A", -1);
    alchemy_cancel_control = Add_Button(alchemy_x + 0x0d, alchemy_y + 0x27, "RVL" + 3, alchemy_cancel_button_picture, "MAGIC" + 4, -1);
    alchemy_ok_control = Add_Button(alchemy_x + 0x60, alchemy_y + 0x27, "RVL" + 3, alchemy_ok_button_picture, "O", -1);
    if (alchemy_gold_to_mana == 1)
        alchemy_direction_control = Add_Button(alchemy_x + 0x42, alchemy_y + 0x27, "RVL" + 3, alchemy_to_mana_button_picture, " ", -1);
    else
        alchemy_direction_control = Add_Button(alchemy_x + 0x42, alchemy_y + 0x27, "RVL" + 3, alchemy_to_gold_button_picture, " ", -1);
    unused_alchemy_panel_control = Add_Click_Area(alchemy_x, alchemy_y, alchemy_x + 0x9d, alchemy_y + 0x41, "RVL" + 3, -1);
    alchemy_screen_control = Add_Click_Area(0, 0, 0x13f, 0xc7, "RVL" + 3, -1);
}

