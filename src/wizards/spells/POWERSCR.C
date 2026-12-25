/*
 * The Additional Power panels, for overland and combat spells; the Disjunction and Spell Binding
 * screen; and the choice of the hero that Resurrection brings back.
 */
#include "GLOBALS.H"
int wizlab_background;
int spell_of_mastery_wizard;
char unused_C9F8[2];
int num_wizard_enchantments[NUM_PLAYERS]; /* by wizard: how many global enchantments they hold */
int *wizard_enchantments[4]; /* [wizard - 1]: their part of active_enchantment_spells */
char unused_CA0E[2];
int max_additional_power; /* the most the slider may add */
int spell_strength; /* cost plus extra power; also the global spell screen's stage (0-119) and the points a
                       target wizard loses */
int animation_frame;
int cur_spell;
int additional_power_slider; /* 3 + percent of the most extra power (4 times the spell's cost) */
int enchantment_list_scroll[5]; /* per wizard 1..4: first of their enchantments shown in their row */
int mastery_transition_animation;
int background_picture;
int dissolve_mask_picture; /* SPECFX.LBX 54 or 55; also the combat Additional Power panel's caster (battle
                              unit, over 19 the wizard) */
int cancel_button;
int hovered_spell_screen_control; /* Get_Hovered_Control's result; the summoning screen keeps the summoned
                                     unit type in it */
int selection_highlight;
int spell_screen_picture;

/*
 * Lets the human player pick which of their dead heroes Resurrection brings back, from a list box
 * of "<name> the <hero type>"; heroes holds the count hero types to offer. Returns the one picked.
 */
int far Pick_Hero_To_Resurrect(int count, int *heroes)
{
    int pick;
    int rows;
    int scrolls;
    char *labels[31];
    char (*label_text)[40];
    int i;

    /* BUG: with 32 or 33 dead heroes the Resurrection list shows only the first 31, and with all
       34 the game hangs after the pick. labels[] and label_text's 0x4D8 bytes hold 31 lines, 30
       heroes and the closing blank line, and Cast_Resurrection offers up to 34: the pointers past
       labels[30] lie over the other locals, set after them, which end the list at 31, and with 34
       the closing line's over the saved BP; label_text runs on only into the near buffer's unused
       rest */
    label_text = Near_Allocate_First(0x4D8);
    for (i = 0; i < count; i++) {
        Far_String_Copy(label_text[i], 0, player_heroes[heroes[i]].name);
        strcat(label_text[i], " the ");
        strcat(label_text[i], unit_types[heroes[i]].name);
        labels[i] = label_text[i];
    }
    strcpy(label_text[i], "");
    labels[i] = label_text[i];
    /* at most 6 rows shown, scrolling through the rest */
    if (count > 6) {
        rows = 6;
        scrolls = 1;
    } else {
        rows = count;
        scrolls = 0;
    }
    pick = Show_List_Box(rows, labels, scrolls, "Select a hero to Ressurect");
    Clear_Controls();
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Show_Back_Page();
    Set_Redraw_Routine(Redraw_Main_Screen, 2);
    /* BUG: Esc or a click outside the Resurrection list brings back a wrong or nonsense hero.
       Show_List_Box gives -1 for these, and heroes[-1] is a stray word of the caller's stack */
    return heroes[pick];
}

/*
 * Loads the overland Additional Power panel's pictures from SPELLSCR.LBX: its background (5), slider
 * knob (3), slider bar (4, drawn animated through work_picture_buf2) and OK button (42).
 */
void far Load_Overland_Additional_Power(void)
{
    Reset_Screen_Space();
    Mark_Space(screen_space);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x28);
    background_picture = Append_LBX_Entry_To_Space("SPELLSCR", 5, screen_space);
    spell_screen_picture2 = Append_LBX_Entry_To_Space("SPELLSCR", 3, screen_space);
    spell_screen_picture3 = Append_LBX_Entry_To_Space("SPELLSCR", 4, screen_space);
    spell_screen_picture = Append_LBX_Entry_To_Space("SPELLSCR", 42, screen_space);
    Reset_Color_Cycle();
}

/*
 * Draws the overland spell book with the Additional Power slider over spell slot spell_screen_subject: sets
 * spell_strength to the spell's cost plus the extra power picked (up to 4 times the cost) and the human
 * wizard's casting_cost to it, casting_cost_left to it less their spell cost reduction.
 */
void far Draw_Overland_Additional_Power(void)
{
    char power_text[10];   /* "+" and the extra power */
    char digits[10];
    int x;
    int y;

    if (spell_screen_subject > 5) {
        x = 5;
    } else {
        x = 165;
    }
    y = spell_screen_subject % 6 * 22 + 21;
    animation_frame = (animation_frame + 1) % 8;
    Restore_Back_Page_From_Page_2();
    Draw_Overland_Spell_Book(16, 10);
    Draw_Picture(x - 4, y + 1, background_picture);
    spell_strength = (additional_power_slider - 3L) * ((long)spell_data[cur_spell].cost << 2) / 100;
    strcpy(power_text, "+");
    itoa(spell_strength, digits, 10);
    strcat(power_text, digits);
    Set_Text_Shadow_Color(0xF6);
    Set_Font_Style_Shadow_Up(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, "Additional Power:");
    Draw_String_Right(x + 144, y + 8, power_text);
    Set_Text_Shadow_Color(0xFB);
    Set_Font_Style_Shadow_Down(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, "Additional Power:");
    Draw_String_Right(x + 144, y + 8, power_text);
    spell_strength += spell_data[cur_spell].cost;
    wizard_records[PLAYER_HUMAN].casting_cost = spell_strength;
    wizard_records[PLAYER_HUMAN].casting_cost_left = spell_strength
        - (long)spell_strength * Spell_Cost_Reduction(PLAYER_HUMAN, cur_spell) / 100;
    Draw_Picture_To_Bitmap(spell_screen_picture3, work_picture_buf2);
    Set_Window(x + 8, 0, x + additional_power_slider + 8, SCREEN_HEIGHT - 1);
    Draw_Bitmap_Clipped(x + animation_frame + 8, y + 23, work_picture_buf2);
    Draw_Bitmap_Clipped(x + animation_frame - 40, y + 23, work_picture_buf2);
    Draw_Picture(x + additional_power_slider + 5, y + 22, spell_screen_picture2);
    Reset_Window();
}

/*
 * Runs the human player's overland Additional Power panel for spell at spell book slot (0..11, 6..
 * the right page; the panel goes on the other page) until OK is picked, leaving the spell's
 * strength in wizard_records[PLAYER_HUMAN].casting_cost and what it costs them in casting_cost_left.
 */
void far Run_Overland_Additional_Power(int spell, int slot)
{
    int input;
    int ok_button;
    int y;
    int x;

    spell_screen_subject = slot;
    if (slot > 5) {
        x = 5;
    } else {
        x = 165;
    }
    y = slot % 6 * 22 + 21;
    Load_Overland_Additional_Power();
    animation_frame = 0;
    spell_strength = spell_data[spell].cost;
    additional_power_slider = 3;
    cur_spell = spell;
    Clear_Controls();
    Add_Slider_Control(x + 12, y + 22, 0, 106, 3, 103, 106, 7, &additional_power_slider, "", -1);
    ok_button = Add_Button(x + 123, y + 18, "", spell_screen_picture, "O", -1);
    Set_Redraw_Routine(Draw_Overland_Additional_Power, 2);
    leave_screen = 0;
    spell_strength = (additional_power_slider - 3L) * ((long)spell_data[cur_spell].cost << 2) / 100;
    spell_strength += spell_data[cur_spell].cost;
    wizard_records[PLAYER_HUMAN].casting_cost = spell_strength;
    wizard_records[PLAYER_HUMAN].casting_cost_left = spell_strength
        - (long)spell_strength * Spell_Cost_Reduction(PLAYER_HUMAN, cur_spell) / 100;
    while (leave_screen == 0) {
        Mark_Time();
        input = Get_Input();
        if (input == ok_button) {
            leave_screen = 1;
        }
        if (leave_screen == 0) {
            Set_Draw_To_Back_Page();
            Draw_Overland_Additional_Power();
            Show_Back_Page();
        }
        Wait_Ticks_After_Mark(2);
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    /* BUG: each time the human player sets an overland spell's Additional Power, a stray word is
       written into low memory (interrupt vectors, BIOS or DOS data) and the panel's pictures stay
       in screen_space. Undo_Space_To_Mark is called without screen_space, so it takes the saved
       DI, Start_Casting_Overland_Spell's spell, for the space, and copies the word at that
       segment's offset 14 over its offset 10. */
    Undo_Space_To_Mark();
}

/*
 * Loads the combat Additional Power panel's pictures as Load_Overland_Additional_Power does, keeping the combat's own
 * screen space, plus the page bitmap and realm bar bitmaps that Draw_Combat_Spell_Book redraws with.
 */
void far Load_Combat_Additional_Power(void)
{
    int i;

    Mark_Space(screen_space);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x28);
    background_picture = Append_LBX_Entry_To_Space("SPELLSCR", 5, screen_space);
    spell_screen_picture2 = Append_LBX_Entry_To_Space("SPELLSCR", 3, screen_space);
    spell_screen_picture3 = Append_LBX_Entry_To_Space("SPELLSCR", 4, screen_space);
    spell_screen_picture = Append_LBX_Entry_To_Space("SPELLSCR", 42, screen_space);
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
    for (i = 0; i < NUM_REALMS; i++) {
        realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
        Draw_Picture_To_Bitmap(spell_screen_pictures[i], realm_bar_pictures[i]);
    }
    Reset_Color_Cycle();
}

/*
 * Draws the combat spell book of caster dissolve_mask_picture with the Additional Power slider over spell slot
 * spell_screen_subject: sets spell_strength to the spell's cost plus the extra power picked (up to
 * max_additional_power) and wizard_records[PLAYER_HUMAN].casting_cost_left to it, less the wizard's spell
 * cost reduction only when the wizard casts (dissolve_mask_picture CASTER_WIZARD or more, past the battle units).
 */
void far Draw_Combat_Additional_Power(void)
{
    char power_text[10];   /* "+" and the extra power */
    char digits[10];
    int x;
    int y;

    if (spell_screen_subject > 5) {
        x = 5;
    } else {
        x = 165;
    }
    y = spell_screen_subject % 6 * 22 + 21;
    animation_frame = (animation_frame + 1) % 8;
    Restore_Back_Page_From_Page_2();
    Draw_Combat_Spell_Book(16, 10, dissolve_mask_picture);
    Draw_Picture(x - 4, y + 1, background_picture);
    spell_strength = (additional_power_slider - 3L) * max_additional_power / 100;
    strcpy(power_text, "+");
    itoa(spell_strength, digits, 10);
    strcat(power_text, digits);
    Set_Text_Shadow_Color(0xF6);
    Set_Font_Style_Shadow_Up(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, "Additional Power:");
    Draw_String_Right(x + 144, y + 8, power_text);
    Set_Text_Shadow_Color(0xFB);
    Set_Font_Style_Shadow_Down(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, "Additional Power:");
    Draw_String_Right(x + 144, y + 8, power_text);
    spell_strength += spell_data[cur_spell].cost;
    if (dissolve_mask_picture > CASTER_WIZARD - 1) {
        wizard_records[PLAYER_HUMAN].casting_cost_left = spell_strength
            - (long)spell_strength * Spell_Cost_Reduction(PLAYER_HUMAN, cur_spell) / 100;
    } else {
        wizard_records[PLAYER_HUMAN].casting_cost_left = spell_strength;
    }
    Draw_Picture_To_Bitmap(spell_screen_picture3, work_picture_buf2);
    Set_Window(x + 8, 0, x + additional_power_slider + 8, SCREEN_HEIGHT - 1);
    Draw_Bitmap_Clipped(x + animation_frame + 8, y + 23, work_picture_buf2);
    Draw_Bitmap_Clipped(x + animation_frame - 40, y + 23, work_picture_buf2);
    Draw_Picture(x + additional_power_slider + 5, y + 22, spell_screen_picture2);
    Reset_Window();
}

/*
 * Runs the human player's combat Additional Power panel for spell at spell book slot, cast by
 * battle unit caster (over 19: the wizard), until OK is picked; returns the spell's strength, its
 * cost plus the extra power picked.
 */
int far Run_Combat_Additional_Power(int spell, int slot, int caster)
{
    int input;
    int ok_button;
    int y;
    int x;  /* also the wizard's cost reduction percent, then their combat cost multiplier */

    spell_screen_subject = slot;
    dissolve_mask_picture = caster;
    cur_spell = spell;
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    /* the extra power: at most 4 times the cost, and what the casting skill and mana left allow */
    if (caster > CASTER_WIZARD - 1) {
        x = Spell_Cost_Reduction(PLAYER_HUMAN, cur_spell);
        max_additional_power = spell_data[cur_spell].cost << 2;
        if ((int)(wizard_records[PLAYER_HUMAN].combat_skill_left * (x + 100L) / 100) < max_additional_power) {
            max_additional_power = wizard_records[PLAYER_HUMAN].combat_skill_left * (x + 100L) / 100;
        }
        while (max_additional_power + spell_data[spell].cost
                - (int)((max_additional_power + (long)spell_data[spell].cost) * x / 100)
            > wizard_records[PLAYER_HUMAN].combat_skill_left) {
            max_additional_power--;
        }
        x = Combat_Cost_Multiplier(PLAYER_HUMAN);
        if ((int)(wizard_records[PLAYER_HUMAN].mana * 10L / x)
            - Calculate_Spell_Cost(PLAYER_HUMAN, spell, 1) < max_additional_power) {
            max_additional_power = (int)(wizard_records[PLAYER_HUMAN].mana * 10L / x)
                - Calculate_Spell_Cost(PLAYER_HUMAN, spell, 1);
        }
    } else {
        /* BUG: when the player's hero casts from an item's charge a spell that costs more than the
           hero's mana, moving the Additional Power slider up takes power away: a hero of 2 mana makes
           a Fire Bolt of 5 weaker by up to 3. The spell is paid for with the charge, but the most
           that may be added is still the mana less the cost, here negative. */
        max_additional_power = battle_units[caster].mana - spell_data[cur_spell].cost;
        if (spell_data[cur_spell].cost << 2 < max_additional_power) {
            max_additional_power = spell_data[cur_spell].cost << 2;
        }
    }
    if (slot > 5) {
        x = 5;
    } else {
        x = 165;
    }
    y = slot % 6 * 22 + 21;
    Load_Combat_Additional_Power();
    animation_frame = 0;
    spell_strength = spell_data[spell].cost;
    additional_power_slider = 3;
    Clear_Controls();
    Add_Slider_Control(x + 12, y + 22, 0, 106, 3, 103, 106, 7, &additional_power_slider, "", -1);
    ok_button = Add_Button(x + 123, y + 18, "", spell_screen_picture, "O", -1);
    Set_Redraw_Routine(Draw_Combat_Additional_Power, 2);
    leave_screen = 0;
    while (leave_screen == 0) {
        Mark_Time();
        input = Get_Input();
        if (input == ok_button) {
            leave_screen = 1;
        }
        if (leave_screen == 0) {
            Set_Draw_To_Back_Page();
            Draw_Combat_Additional_Power();
            Show_Back_Page();
        }
        Wait_Ticks_After_Mark(2);
    }
    Clear_Controls();
    Disable_Redraw_Routine();
    Undo_Space_To_Mark(screen_space);
    Draw_Combat_Background();
    return spell_strength;
}

/*
 * Sets up the Disjunction or Spell Binding screen for spell: draws its frame, one row per rival
 * wizard, over the main screen into page 2, loads its pictures, and lists each wizard's global
 * enchantments.
 */
void far Load_Disjunction_Screen(int spell)
{
    int wizard;
    int left;
    int top;
    int i;

    Near_Allocate_Reset();
    Reset_Screen_Space();
    Near_Allocate_Mark();
    active_enchantment_spells = Near_Allocate_Next(NUM_PLAYERS * NUM_GLOBAL_ENCHANTMENTS * sizeof(int));
    active_enchantment_owners = Near_Allocate_Next(NUM_PLAYERS * NUM_GLOBAL_ENCHANTMENTS);
    Mark_Space(screen_space);
    spell_screen_picture = Append_LBX_Entry_To_Space("SPELLSCR", 1, screen_space);
    left = 50;
    top = (5 - num_players) * 23;
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    /* the frame's top, then its bottom moved up to close it after the last wizard's row */
    Set_Window(0, 0, SCREEN_WIDTH - 1, top + (num_players - 2) * 46 + 56);
    Draw_Clipped_Picture(left, top, spell_screen_picture);
    Set_Window(0, top + (num_players - 2) * 46 + 56, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1);
    Draw_Clipped_Picture(left, top + (num_players - 2) * 46 - 138, spell_screen_picture);
    if (top > 0) {
        VGA_Draw_Line(left, top - 1, left + 208, top - 1, 1);
        VGA_Draw_Line(left, top + (num_players - 2) * 46 + 62, left + 208, top + (num_players - 2) * 46 + 62, 1);
    }
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    Undo_Space_To_Mark(screen_space);
    Mark_Space(screen_space);
    selection_highlight = Append_LBX_Entry_To_Space("SPELLSCR", 7, screen_space);
    Load_Spell_Animation(spell);
    for (wizard = 1; wizard < num_players; wizard++) {
        wizard_portrait_pictures[wizard] = Append_LBX_Entry_To_Space("Lilwiz",
            wizard_records[wizard].portrait * 5 + wizard_records[wizard].banner, screen_space);
    }
    wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 6, screen_space);
    defeated_wizard_gem_picture = Append_LBX_Entry_To_Space("MAGIC", 51, screen_space);
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x64);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x64);
    list_box_up_button = Append_LBX_Entry_To_Space("RESOURCE", 32, screen_space);
    list_box_down_button = Append_LBX_Entry_To_Space("RESOURCE", 33, screen_space);
    for (i = 0; i < num_players; i++) {
        num_wizard_enchantments[i] = 0;
    }
    for (i = 0; i < NUM_PLAYERS * NUM_GLOBAL_ENCHANTMENTS; i++) {
        active_enchantment_spells[i] = -1;
    }
    List_Active_Enchantments();
    for (i = 0; i < num_active_enchantments; i++) {
        num_wizard_enchantments[active_enchantment_owners[i]]++;
    }
    /* the list runs by wizard, so each rival's enchantments start after those before them */
    wizard_enchantments[0] = active_enchantment_spells + num_wizard_enchantments[0];
    wizard_enchantments[1] = active_enchantment_spells
        + (num_wizard_enchantments[0] + num_wizard_enchantments[1]);
    wizard_enchantments[2] = active_enchantment_spells
        + (num_wizard_enchantments[0] + num_wizard_enchantments[1] + num_wizard_enchantments[2]);
    wizard_enchantments[3] = active_enchantment_spells
        + (num_wizard_enchantments[0] + num_wizard_enchantments[1] + num_wizard_enchantments[2]
        + num_wizard_enchantments[3]);
    for (i = 0; i < num_players - 1; i++) {
        enchantment_list_scroll[i] = 0;
    }
}

/*
 * Draws the Disjunction or Spell Binding screen: each rival wizard's portrait or gem with up to
 * three of their global enchantments, the highlight on the one pointed at, and the prompt or result.
 */
void far Draw_Disjunction_Screen(void)
{
    int left;
    int top;
    int line;
    int row_x;
    int row_y;
    char colors[6];
    char name[20];
    int wizard;

    left = 50;
    top = (5 - num_players) * 23;
    colors[0] = 0xF6;
    for (line = 1; line < 6; line++) {
        colors[line] = line + 0xB1;
    }
    Restore_Back_Page_From_Page_2();
    /* hovered_spell_screen_control: the enchantment line pointed at, 3 * (wizard - 1) + line + 1; 0 for none */
    if (hovered_spell_screen_control > 0 && hovered_spell_screen_control <= (num_players - 1) * 3) {
        Draw_Picture(left + 73, top + (hovered_spell_screen_control - 1) * 13
            + (hovered_spell_screen_control - 1) / 3 * 7 + 16, selection_highlight);
    }
    for (wizard = 1; wizard < num_players; wizard++) {
        row_x = left + 8;
        row_y = top + (wizard - 1) * 46 + 14;
        if ((wizard_records[PLAYER_HUMAN].contacted[wizard] == 1 && wizard_fortresses[wizard].active == 1)
            || num_wizard_enchantments[wizard] > 0) {
            Draw_Picture(row_x, row_y, wizard_portrait_pictures[wizard]);
        } else if (wizard_fortresses[wizard].active == 1) {
            Draw_Picture(row_x, row_y, wizard_gem_picture);
        } else {
            Draw_Picture(row_x - 1, row_y - 1, defeated_wizard_gem_picture);
        }
        if (num_wizard_enchantments[wizard] != 0) {
            row_x = left + 0x4C;
            row_y = top + (wizard - 1) * 46 + 18;
            for (line = 0; line < 3; line++) {
                if (num_wizard_enchantments[wizard] <= line + enchantment_list_scroll[wizard - 1]) {
                    break;
                }
                Set_Font(2, 1, 0, 0);
                Set_Text_Background_Color(0xBA);
                Far_String_Copy(name, 0,
                    spell_data[wizard_enchantments[wizard - 1][line + enchantment_list_scroll[wizard - 1]]].name);
                Draw_String(row_x, row_y + line * 13, name);
            }
        }
    }
    Set_Font_Colors(4, colors);
    /* Spell Binding, or else Disjunction; spell_screen_subject is 1 when the spell took */
    if (showing_prompt == 1) {
        strcpy(message_buffer, "Select a spell to ");
        strcat(message_buffer, cur_spell != SPELL_SPELL_BINDING ? "disjunct." : "bind.");
    } else if (spell_screen_subject == 1) {
        strcpy(message_buffer, cur_spell != SPELL_SPELL_BINDING ? "Spell succesfully dispelled."
            : "Spell succesfully bound.");
        if (spell_screen_detail == 1) {
            Draw_Picture(left + 73, top + (hovered_spell_screen_control - 1) * 13
                + (hovered_spell_screen_control - 1) / 3 * 7 + 16, selection_highlight);
        }
    } else {
        strcpy(message_buffer, cur_spell != SPELL_SPELL_BINDING ? "Disjunction unsuccesful"
            : "Spell Binding unsuccesful");
    }
    Draw_String_Centered(left + 105, top + 3, message_buffer);
}

/*
 * Runs the human player's Disjunction, Disjunction True or Spell Binding on the
 * Disjunction screen: they pick a rival wizard's global enchantment, and the spell is tried on it.
 */
int far Run_Disjunction_Screen(int spell, int player)
{
    int input;
    int line;
    int left;
    int top;
    int enchantment;
    int wizard;
    int line_x;
    int line_y;
    int scroll_up_buttons[4];
    int scroll_down_buttons[4];
    int line_areas[12];
    int i;

    left = 50;
    top = (5 - num_players) * 23;
    showing_prompt = 1;
    spell_screen_detail = 0;
    cur_spell = spell;
    Load_Disjunction_Screen(spell);
    if (num_active_enchantments - num_wizard_enchantments[PLAYER_HUMAN] <= 0) {
        strcpy(message_buffer, "There are no global spells to ");
        strcat(message_buffer, spell != SPELL_SPELL_BINDING ? "disjunct." : "bind.");
        Show_Warning(message_buffer);
        enchantment = -1;
        wizard = PLAYER_NONE;
    } else {
        Set_Redraw_Routine(Draw_Disjunction_Screen, 2);
        /* three enchantment lines per rival wizard, and arrows to scroll each wizard's list */
        Clear_Controls();
        for (i = 0; i < (num_players - 1) * 3; i++) {
            line_x = left + 74;
            line_y = top + i % 3 * 13 + i / 3 * 46 + 16;
            line_areas[i] = Add_Click_Area(line_x, line_y, line_x + 120, line_y + 13, "", -1);
        }
        for (i = 0; i < num_players - 1; i++) {
            if (enchantment_list_scroll[i] > 0) {
                scroll_up_buttons[i] = Add_Button(left + 61, top + i * 46 + 19, "", list_box_up_button, "", -1);
            } else {
                scroll_up_buttons[i] = NO_CONTROL;
            }
            if (enchantment_list_scroll[i] + 3 < num_wizard_enchantments[i + 1]) {
                scroll_down_buttons[i] = Add_Button(left + 61, top + i * 46 + 43, "", list_box_down_button, "", -1);
            } else {
                scroll_down_buttons[i] = NO_CONTROL;
            }
        }
        leave_screen = 0;
        while (leave_screen == 0) {
            input = Get_Input();
            /* the line pointed at, if it holds an enchantment */
            hovered_spell_screen_control = Get_Hovered_Control();
            if ((hovered_spell_screen_control - 1) % 3
                >= num_wizard_enchantments[(hovered_spell_screen_control - 1) / 3 + 1]) {
                hovered_spell_screen_control = 0;
            }
            for (i = 0; i < (num_players - 1) * 3; i++) {
                if (line_areas[i] == input && hovered_spell_screen_control != 0) {
                    Play_Click_Sound();
                    enchantment = wizard_enchantments[i / 3][i % 3 + enchantment_list_scroll[i / 3]];
                    wizard = i / 3 + 1;
                    line = i;
                    leave_screen = 1;
                }
            }
            for (i = 0; i < num_players - 1; i++) {
                if (scroll_up_buttons[i] == input && enchantment_list_scroll[i] > 0) {
                    Play_Click_Sound_2();
                    enchantment_list_scroll[i]--;
                }
                if (scroll_down_buttons[i] == input && enchantment_list_scroll[i]
                    + 3 < num_wizard_enchantments[i + 1]) {
                    Play_Click_Sound_2();
                    enchantment_list_scroll[i]++;
                }
            }
            /* the arrows come and go with the scrolling, so the controls are made anew */
            Clear_Controls();
            for (i = 0; i < (num_players - 1) * 3; i++) {
                line_x = left + 74;
                line_y = top + i % 3 * 13 + i / 3 * 46 + 16;
                line_areas[i] = Add_Click_Area(line_x, line_y, line_x + 120, line_y + 13, "", -1);
            }
            for (i = 0; i < num_players - 1; i++) {
                if (enchantment_list_scroll[i] > 0) {
                    scroll_up_buttons[i] = Add_Button(left + 61, top + i * 46 + 19, "", list_box_up_button, "", -1);
                } else {
                    scroll_up_buttons[i] = NO_CONTROL;
                }
                if (enchantment_list_scroll[i] + 3 < num_wizard_enchantments[i + 1]) {
                    scroll_down_buttons[i] = Add_Button(left + 61, top + i * 46 + 43, "", list_box_down_button, "", -1);
                } else {
                    scroll_down_buttons[i] = NO_CONTROL;
                }
            }
            if (leave_screen == 0) {
                Set_Draw_To_Back_Page();
                Draw_Disjunction_Screen();
                Show_Back_Page();
            }
        }
    }
    /* a click anywhere then closes the screen after the spell's result */
    Clear_Controls();
    line_areas[0] = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, "", -1);
    if (enchantment > -1) {
        if (spell != SPELL_SPELL_BINDING) {
            Apply_Disjunction(line, player, spell, wizard);
        } else {
            Apply_Spell_Binding(line, player, spell, wizard);
        }
    }
    Dissolve_To_Main_Screen();
    Undo_Space_To_Mark(screen_space);
    Near_Allocate_Undo();
    /* LATENT BUG: were Disjunction or Spell Binding a Chaos or Death spell, Nature's Wrath would
       strike back at the human player's casting of it only by chance. This returns no value, so
       Cast_Overland_Spell's ok (for Spell Binding, through Cast_Spell_Binding) is whatever is left
       in AX; it reads ok only for Nature's Wrath after a Chaos or Death spell, and Disjunction is
       Arcane, Disjunction True and Spell Binding Sorcery */
}

/*
 * Resolves the human player's Spell Binding on the enchantment at line (3 * (wizard - 1) + its
 * row on screen) of wizard's list: on success it becomes player's; then shows it on the screen.
 * spell is the binding spell.
 * Changed in CP 1.60 (W269FIX): the human player's Spell Binding always takes the enchantment, with
 * no roll.
 */
void far Apply_Spell_Binding(int line, int player, int spell, int wizard)
{
    int success;
    signed char *enchantments;
    int left;
    int line_x;
    int top;
    int line_y;
    int animation_x;
    int input;
    int enchantment;
    char name[20];
    int frame;
    int chance;  /* later half the spell name's width in pixels */

    left = 50;
    top = (5 - num_players) * 23;
    Build_Remap_Table_Range(9, 10);
    enchantment = wizard_enchantments[wizard - 1][line % 3 + enchantment_list_scroll[wizard - 1]];
    /* the computer's Spell Binding (Cast_Spell_Binding) has no such 20 times strength */
    wizard_records[player].casting_cost *= 20;
    success = 0;
    /* BUG: the human player's Spell Binding takes enchantments from a wizard with Archmage or
       Sorcery Mastery more easily, not less. Cost_Against_Dispel should multiply the enchantment's
       cost, as in the computer's Spell Binding; here it multiplies the chance itself, by the
       target's Archmage and Sorcery Mastery (Spell Binding's realm) */
    chance = spell_data[enchantment].cost + wizard_records[player].casting_cost;
    chance = wizard_records[player].casting_cost * 250L / chance;
    chance = Cost_Against_Dispel(chance, wizard, spell_data[spell].realm);
    if (Roll_Die(250) <= chance) {
        success = 1;
        enchantments = wizard_records[wizard].enchantments;
        enchantments[spell_data[enchantment].effect.w] = 0;
        enchantments = wizard_records[player].enchantments;
        enchantments[spell_data[enchantment].effect.w] = player + 1;
    }
    spell_screen_subject = success;
    line_x = left + 73;
    line_y = top + line * 13 + line / 3 * 7 + 16;
    Far_String_Copy(name, 0, spell_data[enchantment].name);
    chance = strlen(name);
    chance = chance * 5 / 2;
    animation_x = line_x + chance - 18;
    /* the spell's animation over the name; on success the name then shrinks away, and the
       animation flies off to the left */
    input = 0;
    for (frame = 0; frame < 54 && input == 0; frame++) {
        input = Get_Input();
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Disjunction_Screen();
        if (frame > 23) {
            showing_prompt = 0;
        }
        if (success == 1) {
            Create_Blank_Bitmap(126, 12, work_picture_buf2);
            if (frame > 23 && frame < 36) {
                spell_screen_detail = 1;
                Set_Font(2, 1, 0, 0);
                Draw_String_To_Bitmap(3, 2, name, work_picture_buf2);
                Scale_Bitmap(work_picture_buf2, 100 - (frame - 23) * 8, 100);
                Draw_Bitmap(line_x + (frame - 23) * chance * 8 / 100, line_y, work_picture_buf2);
            }
        }
        Reset_Window();
        if (frame < 36) {
            Draw_Picture(animation_x, line_y - 1, spell_animation);
        } else {
            Draw_Clipped_Picture(animation_x - animation_x / 12 * (frame - 35), line_y, spell_animation);
        }
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    if (success == 1) {
        spell_screen_detail = 1;
    }
    Wait_For_Input();
}

/*
 * Resolves the human player's Disjunction or Disjunction True (spell) on the enchantment at line
 * (3 * (wizard - 1) + its row on screen) of wizard's list: on success it ends; then shows it.
 */
void far Apply_Disjunction(int line, int player, int spell, int wizard)
{
    int success;
    signed char *enchantments;
    int left;
    int line_x;
    int top;
    int line_y;
    int input;
    int enchantment;
    int frame;
    int chance;

    left = 50;
    top = (5 - num_players) * 23;
    enchantment = wizard_enchantments[wizard - 1][line % 3 + enchantment_list_scroll[wizard - 1]];
    /* BUG: Runemaster does not double the strength of the human player's Disjunction, as it does
       the computer's: unlike Cast_Overland_Spell, this never doubles casting_cost for runemaster */
    if (spell == SPELL_DISJUNCTION_TRUE) {
        wizard_records[player].casting_cost *= 3;
    }
    success = 0;
    /* BUG: the human player's Disjunction ends enchantments of a wizard with Archmage (or, for
       Disjunction True, Sorcery Mastery) more easily, not less. Cost_Against_Dispel should
       multiply the enchantment's cost, as in the computer's Disjunction; here it multiplies the
       chance itself, by the target's Archmage and, for Disjunction True, Sorcery Mastery */
    chance = spell_data[enchantment].cost + wizard_records[player].casting_cost;
    chance = wizard_records[player].casting_cost * 250L / chance;
    chance = Cost_Against_Dispel(chance, wizard, spell_data[spell].realm);
    if (Roll_Die(250) <= chance) {
        success = 1;
        enchantments = wizard_records[wizard].enchantments;
        enchantments[spell_data[enchantment].effect.w] = 0;
    }
    spell_screen_subject = success;
    line_x = left + 73;
    line_y = top + line * 13 + line / 3 * 7 + 16;
    /* the spell's animation over the line; on success the highlight fades in over it */
    input = 0;
    for (frame = 0; frame < 24 && input == 0; frame++) {
        input = Get_Input();
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Disjunction_Screen();
        if (frame > 10) {
            showing_prompt = 0;
        }
        if (success == 1 && frame > 10) {
            Draw_Picture_To_Bitmap(selection_highlight, work_picture_buf1);
            if ((frame - 11) * 10 < 100) {
                Dissolve_Bitmap(work_picture_buf1, (frame - 11) * 10);
            }
            Draw_Bitmap(line_x, line_y, work_picture_buf1);
        }
        Draw_Picture(line_x - 4, line_y - 12, spell_animation);
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    spell_screen_detail = 1;
    Wait_For_Input();
}
