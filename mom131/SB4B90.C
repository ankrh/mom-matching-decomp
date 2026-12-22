#include "MOM.H"
int wizlab_background;
int spell_of_mastery_wizard;
char g_C9F8[2];
int num_wizard_enchantments[6]; /* by wizard: how many global enchantments they hold */
int *wizard1_enchantments;
int *wizard2_enchantments;
int *wizard3_enchantments;
int *wizard4_enchantments;
char g_CA0E[2];
int max_additional_power;
int g_CA12;
int animation_frame;
int cur_spell;
int additional_power_slider; /* 3 + percent of the most extra power (4 times the spell's cost) */
int enchantment_list_scroll[5]; /* per wizard 1..4: first of their enchantments shown in their row */
int mastery_transition_animation;
int background_picture;
int g_CA28;
int cancel_button;
int g_CA2C;
int selection_highlight;
int g_CA30;
char the_text[5] = " the ";
char blank_text[1] = {0};
char select_hero_to_resurrect_text[27] = "Select a hero to Ressurect";
char spellscr_lbx[9] = "SPELLSCR";
char plus_text[2] = "+";
char additional_power_text[18] = "Additional Power:";
char ok_hotkey[2] = "O";
char lilwiz_lbx[7] = "Lilwiz";
char magic_lbx[6] = "MAGIC";
char resource_lbx[9] = "RESOURCE";
char select_spell_to_text[19] = "Select a spell to ";
char disjunct_text[10] = "disjunct.";
char bind_text[6] = "bind.";
char spell_dispelled_text[29] = "Spell succesfully dispelled.";
char spell_bound_text[25] = "Spell succesfully bound.";
char disjunction_failed_text[24] = "Disjunction unsuccesful";
char spell_binding_failed_text[26] = "Spell Binding unsuccesful";
char no_global_spells_text[31] = "There are no global spells to ";

/*
 * Builds a list of labels, one per player_heroes entry in list[0..count-1] (its name, then
 * the_text and the unit_types name), with blank_text after them; shows it with FUN_CF89D (at most
 * 6 rows, with a flag set when count is over 6), redraws the screen and returns the list entry
 * picked.
 */
int far FUN_B4B90(int count, int *list)
{
    int pick;
    int n;
    int more;
    char *labels[31];
    char (*buf)[40];
    int i;

    buf = Near_Allocate_First(0x4D8);
    for (i = 0; i < count; i++) {
        Far_String_Copy(buf[i], 0, &player_heroes[list[i]]);
        strcat(buf[i], the_text);
        strcat(buf[i], unit_types[list[i]].name);
        labels[i] = buf[i];
    }
    strcpy(buf[i], blank_text);
    labels[i] = buf[i];
    if (count > 6) {
        n = 6;
        more = 1;
    } else {
        n = count;
        more = 0;
    }
    pick = FUN_CF89D(n, labels, more, select_hero_to_resurrect_text);
    Clear_Controls();
    Reset_Screen_Space();
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Show_Back_Page();
    Set_Redraw_Routine(Redraw_Main_Screen, 2);
    return list[pick];
}

/*
 * Calls Reset_Screen_Space and Mark_Space(screen_space), sets work_picture_buf2 from Allocate_Next_Space_Block, loads
 * entries 5, 3, 4 and 0x2A of file spellscr_lbx into background_picture, g_CA42, g_CA40 and
 * g_CA30, then calls Reset_Color_Cycle.
 */
void far FUN_B4CDD(void)
{
    Reset_Screen_Space();
    Mark_Space(screen_space);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x28);
    background_picture = Append_LBX_Entry_To_Space(spellscr_lbx, 5, screen_space);
    g_CA42 = Append_LBX_Entry_To_Space(spellscr_lbx, 3, screen_space);
    g_CA40 = Append_LBX_Entry_To_Space(spellscr_lbx, 4, screen_space);
    g_CA30 = Append_LBX_Entry_To_Space(spellscr_lbx, 0x2A, screen_space);
    Reset_Color_Cycle();
}

/*
 * Draws the overland spell book with the Additional Power slider over spell slot g_CA50: sets
 * g_CA12 to the spell's cost plus the extra power picked (up to 4 times the cost) and the human
 * wizard's casting_cost to it, casting_cost_left to it less their spell cost reduction.
 */
void far Draw_Overland_Additional_Power(void)
{
    char power_text[10];   /* "+" and the extra power */
    char digits[10];
    int x;
    int y;

    if (g_CA50 > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = g_CA50 % 6 * 0x16 + 0x15;
    animation_frame = (animation_frame + 1) % 8;
    Restore_Back_Page_From_Page_2();
    Draw_Overland_Spell_Book(0x10, 0xA);
    Draw_Picture(x - 4, y + 1, background_picture);
    g_CA12 = (additional_power_slider - 3L) * ((long)spell_data[cur_spell].cost << 2) / 100;
    strcpy(power_text, plus_text);
    itoa(g_CA12, digits, 10);
    strcat(power_text, digits);
    Set_Text_Shadow_Color(0xF6);
    Set_Font_Style_Shadow_Up(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, additional_power_text);
    Draw_String_Right(x + 0x90, y + 8, power_text);
    Set_Text_Shadow_Color(0xFB);
    Set_Font_Style_Shadow_Down(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, additional_power_text);
    Draw_String_Right(x + 0x90, y + 8, power_text);
    g_CA12 += spell_data[cur_spell].cost;
    wizard_records[0].casting_cost = g_CA12;
    wizard_records[0].casting_cost_left = g_CA12 - (long)g_CA12 * Spell_Cost_Reduction(0, cur_spell) / 100;
    Draw_Picture_To_Bitmap(g_CA40, work_picture_buf2);
    Set_Window(x + 8, 0, x + additional_power_slider + 8, 0xC7);
    Draw_Bitmap_Clipped(x + animation_frame + 8, y + 0x17, work_picture_buf2);
    Draw_Bitmap_Clipped(x + animation_frame - 0x28, y + 0x17, work_picture_buf2);
    Draw_Picture(x + additional_power_slider + 5, y + 0x16, g_CA42);
    Reset_Window();
}

/*
 * Sets up the panel of Draw_Overland_Additional_Power for a spell at slot, with a additional_power_slider slider (from
 * 3) and a ok_hotkey button, then redraws it until the button is picked, leaving g_CA12 and
 * wizard_records[0].f_50/f_4E.
 */
void far FUN_B4FCD(int spell, int slot)
{
    int key;
    int done_key;
    int y;
    int x;

    g_CA50 = slot;
    if (slot > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = slot % 6 * 0x16 + 0x15;
    FUN_B4CDD();
    animation_frame = 0;
    g_CA12 = spell_data[spell].cost;
    additional_power_slider = 3;
    cur_spell = spell;
    Clear_Controls();
    Add_Slider_Control(x + 0xC, y + 0x16, 0, 0x6A, 3, 0x67, 0x6A, 7, &additional_power_slider, blank_text, -1);
    done_key = Add_Button(x + 0x7B, y + 0x12, blank_text, g_CA30, ok_hotkey, -1);
    Set_Redraw_Routine(Draw_Overland_Additional_Power, 2);
    leave_screen = 0;
    g_CA12 = (additional_power_slider - 3L) * ((long)spell_data[cur_spell].cost << 2) / 100;
    g_CA12 += spell_data[cur_spell].cost;
    wizard_records[0].casting_cost = g_CA12;
    wizard_records[0].casting_cost_left = g_CA12 - (long)g_CA12 * Spell_Cost_Reduction(0, cur_spell) / 100;
    while (leave_screen == 0) {
        Mark_Time();
        key = Get_Input();
        if (key == done_key) {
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
    ((void (far *)(void))Undo_Space_To_Mark)();
}

/*
 * Loads the same screen_space/spellscr_lbx data as FUN_B4CDD (without Reset_Screen_Space), sets
 * work_picture_buf1 from Allocate_Next_Space_Block, fills realm_bar_pictures[0..5] the same way, each passed to
 * Draw_Picture_To_Bitmap with realm_bar_segment_pictures[i], then calls Reset_Color_Cycle.
 */
void far FUN_B518E(void)
{
    int i;

    Mark_Space(screen_space);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x28);
    background_picture = Append_LBX_Entry_To_Space(spellscr_lbx, 5, screen_space);
    g_CA42 = Append_LBX_Entry_To_Space(spellscr_lbx, 3, screen_space);
    g_CA40 = Append_LBX_Entry_To_Space(spellscr_lbx, 4, screen_space);
    g_CA30 = Append_LBX_Entry_To_Space(spellscr_lbx, 0x2A, screen_space);
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x442);
    for (i = 0; i < 6; i++) {
        realm_bar_pictures[i] = Allocate_Next_Space_Block(screen_space, 4);
        Draw_Picture_To_Bitmap(realm_bar_segment_pictures[i], realm_bar_pictures[i]);
    }
    Reset_Color_Cycle();
}

/*
 * Draws the combat spell book of caster g_CA28 with the Additional Power slider over spell slot
 * g_CA50: sets g_CA12 to the spell's cost plus the extra power picked (up to max_additional_power)
 * and wizard_records[0].casting_cost_left to it, less the wizard's spell cost reduction only when
 * the wizard casts (g_CA28 over 0x13, past the battle units).
 */
void far Draw_Combat_Additional_Power(void)
{
    char power_text[10];   /* "+" and the extra power */
    char digits[10];
    int x;
    int y;

    if (g_CA50 > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = g_CA50 % 6 * 0x16 + 0x15;
    animation_frame = (animation_frame + 1) % 8;
    Restore_Back_Page_From_Page_2();
    Draw_Combat_Spell_Book(0x10, 0xA, g_CA28);
    Draw_Picture(x - 4, y + 1, background_picture);
    g_CA12 = (additional_power_slider - 3L) * max_additional_power / 100;
    strcpy(power_text, plus_text);
    itoa(g_CA12, digits, 10);
    strcat(power_text, digits);
    Set_Text_Shadow_Color(0xF6);
    Set_Font_Style_Shadow_Up(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, additional_power_text);
    Draw_String_Right(x + 0x90, y + 8, power_text);
    Set_Text_Shadow_Color(0xFB);
    Set_Font_Style_Shadow_Down(4, 4, 4, 4);
    Set_Text_Background_Color(6);
    Draw_String(x + 4, y + 8, additional_power_text);
    Draw_String_Right(x + 0x90, y + 8, power_text);
    g_CA12 += spell_data[cur_spell].cost;
    if (g_CA28 > 0x13) {
        wizard_records[0].casting_cost_left = g_CA12 - (long)g_CA12 * Spell_Cost_Reduction(0, cur_spell) / 100;
    } else {
        wizard_records[0].casting_cost_left = g_CA12;
    }
    Draw_Picture_To_Bitmap(g_CA40, work_picture_buf2);
    Set_Window(x + 8, 0, x + additional_power_slider + 8, 0xC7);
    Draw_Bitmap_Clipped(x + animation_frame + 8, y + 0x17, work_picture_buf2);
    Draw_Bitmap_Clipped(x + animation_frame - 0x28, y + 0x17, work_picture_buf2);
    Draw_Picture(x + additional_power_slider + 5, y + 0x16, g_CA42);
    Reset_Window();
}

/*
 * Caps the slider range max_additional_power (by wizard_records[0].f_4C, wizard_records[0].f_25C
 * and Calculate_Spell_Cost past unit 0x13, else by battle_units[unit].f_40), runs the Draw_Combat_Additional_Power
 * panel until its button is picked, and returns g_CA12.
 */
int far FUN_B54BD(int spell, int slot, int unit)
{
    int key;
    int done_key;
    int y;
    int x;

    g_CA50 = slot;
    g_CA28 = unit;
    cur_spell = spell;
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    if (unit > 0x13) {
        x = Spell_Cost_Reduction(0, cur_spell);
        max_additional_power = spell_data[cur_spell].cost << 2;
        if ((int)(wizard_records[0].combat_skill_left * (x + 100L) / 100) < max_additional_power) {
            max_additional_power = wizard_records[0].combat_skill_left * (x + 100L) / 100;
        }
        while (max_additional_power + spell_data[spell].cost
               - (int)((max_additional_power + (long)spell_data[spell].cost) * x / 100) > wizard_records[0].combat_skill_left) {
            max_additional_power--;
        }
        x = Combat_Cost_Multiplier(0);
        if ((int)(wizard_records[0].mana * 10L / x) - Calculate_Spell_Cost(0, spell, 1) < max_additional_power) {
            max_additional_power = (int)(wizard_records[0].mana * 10L / x) - Calculate_Spell_Cost(0, spell, 1);
        }
    } else {
        max_additional_power = battle_units[unit].mana - spell_data[cur_spell].cost;
        if (spell_data[cur_spell].cost << 2 < max_additional_power) {
            max_additional_power = spell_data[cur_spell].cost << 2;
        }
    }
    if (slot > 5) {
        x = 5;
    } else {
        x = 0xA5;
    }
    y = slot % 6 * 0x16 + 0x15;
    FUN_B518E();
    animation_frame = 0;
    g_CA12 = spell_data[spell].cost;
    additional_power_slider = 3;
    Clear_Controls();
    Add_Slider_Control(x + 0xC, y + 0x16, 0, 0x6A, 3, 0x67, 0x6A, 7, &additional_power_slider, blank_text, -1);
    done_key = Add_Button(x + 0x7B, y + 0x12, blank_text, g_CA30, ok_hotkey, -1);
    Set_Redraw_Routine(Draw_Combat_Additional_Power, 2);
    leave_screen = 0;
    while (leave_screen == 0) {
        Mark_Time();
        key = Get_Input();
        if (key == done_key) {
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
    return g_CA12;
}

/*
 * Allocates active_enchantment_spells/active_enchantment_owners, draws a backdrop sized by
 * num_players, loads g_CA30, selection_highlight, wizard_portrait_pictures[1..] (from
 * wizard_records[i]), wizard_gem_picture/2, work_picture_buf1/6 and list_box_down_button/4, then
 * counts active_enchantment_owners into num_wizard_enchantments, points
 * wizard1_enchantments..wizard4_enchantments at the running sums in active_enchantment_spells and
 * clears enchantment_list_scroll.
 */
void far FUN_B57C8(int arg)
{
    int i;
    int x;
    int y;
    int j;

    Near_Allocate_Reset();
    Reset_Screen_Space();
    Near_Allocate_Mark();
    active_enchantment_spells = Near_Allocate_Next(0x120);
    active_enchantment_owners = Near_Allocate_Next(0x90);
    Mark_Space(screen_space);
    g_CA30 = Append_LBX_Entry_To_Space(spellscr_lbx, 1, screen_space);
    x = 0x32;
    y = (5 - num_players) * 0x17;
    Set_Draw_To_Back_Page();
    Redraw_Main_Screen();
    Set_Window(0, 0, 0x13F, y + (num_players - 2) * 0x2E + 0x38);
    Draw_Clipped_Picture(x, y, g_CA30);
    Set_Window(0, y + (num_players - 2) * 0x2E + 0x38, 0x13F, 0xC7);
    Draw_Clipped_Picture(x, y + (num_players - 2) * 0x2E - 0x8A, g_CA30);
    if (y > 0) {
        VGA_Draw_Line(x, y - 1, x + 0xD0, y - 1, 1);
        VGA_Draw_Line(x, y + (num_players - 2) * 0x2E + 0x3E, x + 0xD0,
                  y + (num_players - 2) * 0x2E + 0x3E, 1);
    }
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    Undo_Space_To_Mark(screen_space);
    Mark_Space(screen_space);
    selection_highlight = Append_LBX_Entry_To_Space(spellscr_lbx, 7, screen_space);
    Load_Spell_Animation(arg);
    for (i = 1; i < num_players; i++) {
        wizard_portrait_pictures[i] = Append_LBX_Entry_To_Space(lilwiz_lbx, wizard_records[i].portrait * 5 + wizard_records[i].banner, screen_space);
    }
    wizard_gem_picture = Append_LBX_Entry_To_Space(magic_lbx, 6, screen_space);
    defeated_wizard_gem_picture = Append_LBX_Entry_To_Space(magic_lbx, 0x33, screen_space);
    work_picture_buf1 = Allocate_Next_Space_Block(screen_space, 0x64);
    work_picture_buf2 = Allocate_Next_Space_Block(screen_space, 0x64);
    list_box_up_button = Append_LBX_Entry_To_Space(resource_lbx, 0x20, screen_space);
    list_box_down_button = Append_LBX_Entry_To_Space(resource_lbx, 0x21, screen_space);
    for (j = 0; j < num_players; j++) {
        num_wizard_enchantments[j] = 0;
    }
    for (j = 0; j < 0x90; j++) {
        active_enchantment_spells[j] = -1;
    }
    List_Active_Enchantments();
    for (j = 0; j < num_active_enchantments; j++) {
        num_wizard_enchantments[active_enchantment_owners[j]]++;
    }
    wizard1_enchantments = active_enchantment_spells + num_wizard_enchantments[0];
    wizard2_enchantments = active_enchantment_spells + (num_wizard_enchantments[0] + num_wizard_enchantments[1]);
    wizard3_enchantments = active_enchantment_spells + (num_wizard_enchantments[0] + num_wizard_enchantments[1] + num_wizard_enchantments[2]);
    wizard4_enchantments = active_enchantment_spells + (num_wizard_enchantments[0] + num_wizard_enchantments[1] + num_wizard_enchantments[2] + num_wizard_enchantments[3]);
    for (j = 0; j < num_players - 1; j++) {
        enchantment_list_scroll[j] = 0;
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

    left = 0x32;
    top = (5 - num_players) * 0x17;
    colors[0] = 0xF6;
    for (line = 1; line < 6; line++) {
        colors[line] = line + 0xB1;
    }
    Restore_Back_Page_From_Page_2();
    /* g_CA2C: the enchantment line pointed at, 3 * (wizard - 1) + line + 1; 0 for none */
    if (g_CA2C > 0 && (num_players - 1) * 3 >= g_CA2C) {
        Draw_Picture(left + 0x49, top + (g_CA2C - 1) * 0xD + (g_CA2C - 1) / 3 * 7 + 0x10, selection_highlight);
    }
    for (wizard = 1; wizard < num_players; wizard++) {
        row_x = left + 8;
        row_y = top + (wizard - 1) * 0x2E + 0xE;
        if ((wizard_records[0].contacted[wizard] == 1 && wizard_fortresses[wizard].active == 1)
            || num_wizard_enchantments[wizard] > 0) {
            Draw_Picture(row_x, row_y, wizard_portrait_pictures[wizard]);
        } else if (wizard_fortresses[wizard].active == 1) {
            Draw_Picture(row_x, row_y, wizard_gem_picture);
        } else {
            Draw_Picture(row_x - 1, row_y - 1, defeated_wizard_gem_picture);
        }
        if (num_wizard_enchantments[wizard] != 0) {
            row_x = left + 0x4C;
            row_y = top + (wizard - 1) * 0x2E + 0x12;
            for (line = 0; line < 3; line++) {
                if (num_wizard_enchantments[wizard] <= line + enchantment_list_scroll[wizard - 1]) {
                    break;
                }
                Set_Font(2, 1, 0, 0);
                Set_Text_Background_Color(0xBA);
                /* wizard1_enchantments..wizard4_enchantments, indexed as one array */
                Far_String_Copy(name, 0, &spell_data[(&wizard1_enchantments)[wizard - 1][line + enchantment_list_scroll[wizard - 1]]]);
                Draw_String(row_x, row_y + line * 0xD, name);
            }
        }
    }
    Set_Font_Colors(4, colors);
    /* spell 0x4C is Spell Binding, any other Disjunction; g_CA50 is 1 when the spell took */
    if (showing_prompt == 1) {
        strcpy(message_buffer, select_spell_to_text);
        strcat(message_buffer, cur_spell != 0x4C ? disjunct_text : bind_text);
    } else if (g_CA50 == 1) {
        strcpy(message_buffer, cur_spell != 0x4C ? spell_dispelled_text : spell_bound_text);
        if (g_CA52 == 1) {
            Draw_Picture(left + 0x49, top + (g_CA2C - 1) * 0xD + (g_CA2C - 1) / 3 * 7 + 0x10, selection_highlight);
        }
    } else {
        strcpy(message_buffer, cur_spell != 0x4C ? disjunction_failed_text : spell_binding_failed_text);
    }
    Draw_String_Centered(left + 0x69, top + 3, message_buffer);
}

/*
 * Sets up the FUN_B57C8 screen for spell; with no entries outside num_wizard_enchantments[0] shows
 * a no_global_spells_text message, else lets the player pick a name field (scrolling rows with the
 * list_box_up_button/list_box_down_button buttons via enchantment_list_scroll) and runs FUN_B6276
 * (spell 0x4C) or FUN_B6576 on the pick.
 */
int far FUN_B5DC0(int spell, int player)
{
    int key;
    int pos;
    int x;
    int y;
    int picked;
    int row;
    int x2;
    int y2;
    int down[4];
    int up[4];
    int fields[12];
    int i;

    x = 0x32;
    y = (5 - num_players) * 0x17;
    showing_prompt = 1;
    g_CA52 = 0;
    cur_spell = spell;
    FUN_B57C8(spell);
    if (num_active_enchantments - num_wizard_enchantments[0] <= 0) {
        strcpy(message_buffer, no_global_spells_text);
        strcat(message_buffer, spell != 0x4C ? disjunct_text : bind_text);
        FUN_CF636(message_buffer);
        picked = -1;
        row = -1;
    } else {
        Set_Redraw_Routine(Draw_Disjunction_Screen, 2);
        Clear_Controls();
        for (i = 0; i < (num_players - 1) * 3; i++) {
            x2 = x + 0x4A;
            y2 = y + i % 3 * 0xD + i / 3 * 0x2E + 0x10;
            fields[i] = Add_Click_Area(x2, y2, x2 + 0x78, y2 + 0xD, blank_text, -1);
        }
        for (i = 0; i < num_players - 1; i++) {
            if (enchantment_list_scroll[i] > 0) {
                down[i] = Add_Button(x + 0x3D, y + i * 0x2E + 0x13, blank_text, list_box_up_button, blank_text, -1);
            } else {
                down[i] = -1000;
            }
            if (enchantment_list_scroll[i] + 3 < num_wizard_enchantments[i + 1]) {
                up[i] = Add_Button(x + 0x3D, y + i * 0x2E + 0x2B, blank_text, list_box_down_button, blank_text, -1);
            } else {
                up[i] = -1000;
            }
        }
        leave_screen = 0;
        while (leave_screen == 0) {
            key = Get_Input();
            g_CA2C = Get_Hovered_Control();
            if ((g_CA2C - 1) % 3 >= num_wizard_enchantments[(g_CA2C - 1) / 3 + 1]) {
                g_CA2C = 0;
            }
            for (i = 0; i < (num_players - 1) * 3; i++) {
                if (fields[i] == key && g_CA2C != 0) {
                    Play_Click_Sound();
                    picked = (&wizard1_enchantments)[i / 3][i % 3 + enchantment_list_scroll[i / 3]];
                    row = i / 3 + 1;
                    pos = i;
                    leave_screen = 1;
                }
            }
            for (i = 0; i < num_players - 1; i++) {
                if (down[i] == key && enchantment_list_scroll[i] > 0) {
                    Play_Click_Sound_2();
                    enchantment_list_scroll[i]--;
                }
                if (up[i] == key && enchantment_list_scroll[i] + 3 < num_wizard_enchantments[i + 1]) {
                    Play_Click_Sound_2();
                    enchantment_list_scroll[i]++;
                }
            }
            Clear_Controls();
            for (i = 0; i < (num_players - 1) * 3; i++) {
                x2 = x + 0x4A;
                y2 = y + i % 3 * 0xD + i / 3 * 0x2E + 0x10;
                fields[i] = Add_Click_Area(x2, y2, x2 + 0x78, y2 + 0xD, blank_text, -1);
            }
            for (i = 0; i < num_players - 1; i++) {
                if (enchantment_list_scroll[i] > 0) {
                    down[i] = Add_Button(x + 0x3D, y + i * 0x2E + 0x13, blank_text, list_box_up_button, blank_text, -1);
                } else {
                    down[i] = -1000;
                }
                if (enchantment_list_scroll[i] + 3 < num_wizard_enchantments[i + 1]) {
                    up[i] = Add_Button(x + 0x3D, y + i * 0x2E + 0x2B, blank_text, list_box_down_button, blank_text, -1);
                } else {
                    up[i] = -1000;
                }
            }
            if (leave_screen == 0) {
                Set_Draw_To_Back_Page();
                Draw_Disjunction_Screen();
                Show_Back_Page();
            }
        }
    }
    Clear_Controls();
    fields[0] = Add_Click_Area(0, 0, 0x13F, 0xC7, blank_text, -1);
    if (picked > -1) {
        if (spell != 0x4C) {
            FUN_B6576(pos, player, spell, row);
        } else {
            FUN_B6276(pos, player, spell, row);
        }
    }
    FUN_B16CC();
    Undo_Space_To_Mark(screen_space);
    Near_Allocate_Undo();
}
/*
 * Multiplies wizard_records[player].f_50 by 20, rolls it against the spell_data cost of the entry
 * at pos of row (via Cost_Against_Dispel); on success moves that entry's wizard_records f_482 mark
 * from row to player; sets g_CA50 to the result, then animates the Draw_Disjunction_Screen screen for up to 0x36
 * frames.
 */
void far FUN_B6276(int pos, int player, int other, int row)
{
    int flag;
    signed char *p;
    int x;
    int x2;
    int y;
    int y2;
    int x3;
    int key;
    int spell;
    char name[20];
    int i;
    int n;

    x = 0x32;
    y = (5 - num_players) * 0x17;
    Build_Remap_Table_Range(9, 10);
    spell = (&wizard1_enchantments)[row - 1][pos % 3 + enchantment_list_scroll[row - 1]];
    wizard_records[player].casting_cost *= 0x14;
    flag = 0;
    n = spell_data[spell].cost + wizard_records[player].casting_cost;
    n = wizard_records[player].casting_cost * 250L / n;
    n = Cost_Against_Dispel(n, row, spell_data[other].realm);
    if (Roll_Die(0xFA) <= n) {
        flag = 1;
        p = wizard_records[row].enchantments;
        p[spell_data[spell].f_20.w] = 0;
        p = wizard_records[player].enchantments;
        p[spell_data[spell].f_20.w] = player + 1;
    }
    g_CA50 = flag;
    x2 = x + 0x49;
    y2 = y + pos * 0xD + pos / 3 * 7 + 0x10;
    Far_String_Copy(name, 0, &spell_data[spell]);
    n = strlen(name);
    n = n * 5 / 2;
    x3 = x2 + n - 0x12;
    key = 0;
    for (i = 0; i < 0x36 && key == 0; i++) {
        key = Get_Input();
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Disjunction_Screen();
        if (i > 0x17) {
            showing_prompt = 0;
        }
        if (flag == 1) {
            Create_Blank_Bitmap(0x7E, 0xC, work_picture_buf2);
            if (i > 0x17 && i < 0x24) {
                g_CA52 = 1;
                ((void (far *)(int, int, int, int))Set_Font)(2, 1, 0, 0);
                Draw_String_To_Bitmap(3, 2, name, work_picture_buf2);
                Scale_Bitmap(work_picture_buf2, 100 - (i - 0x17) * 8, 100);
                Draw_Bitmap(x2 + (i - 0x17) * n * 8 / 100, y2, work_picture_buf2);
            }
        }
        Reset_Window();
        if (i < 0x24) {
            Draw_Picture(x3, y2 - 1, spell_animation);
        } else {
            Draw_Clipped_Picture(x3 - x3 / 12 * (i - 0x23), y2, spell_animation);
        }
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    if (flag == 1) {
        g_CA52 = 1;
    }
    Wait_For_Input();
}

/*
 * Like FUN_B6276 (f_50 tripled when other is 0x3D), but on success only clears row's f_482 mark;
 * then animates the Draw_Disjunction_Screen screen for up to 0x18 frames, drawing selection_highlight through
 * work_picture_buf1 (Dissolve_Bitmap by (i - 11) * 10 while under 100) after frame 10, and sets
 * g_CA52.
 */
void far FUN_B6576(int pos, int player, int other, int row)
{
    int flag;
    signed char *p;
    int x;
    int x2;
    int y;
    int y2;
    int key;
    int spell;
    int i;
    int n;

    x = 0x32;
    y = (5 - num_players) * 0x17;
    spell = (&wizard1_enchantments)[row - 1][pos % 3 + enchantment_list_scroll[row - 1]];
    if (other == 0x3D) {
        wizard_records[player].casting_cost *= 3;
    }
    flag = 0;
    n = spell_data[spell].cost + wizard_records[player].casting_cost;
    n = wizard_records[player].casting_cost * 250L / n;
    n = Cost_Against_Dispel(n, row, spell_data[other].realm);
    if (Roll_Die(0xFA) <= n) {
        flag = 1;
        p = wizard_records[row].enchantments;
        p[spell_data[spell].f_20.w] = 0;
    }
    g_CA50 = flag;
    x2 = x + 0x49;
    y2 = y + pos * 0xD + pos / 3 * 7 + 0x10;
    key = 0;
    for (i = 0; i < 0x18 && key == 0; i++) {
        key = Get_Input();
        Mark_Time();
        Set_Draw_To_Back_Page();
        Draw_Disjunction_Screen();
        if (i > 10) {
            showing_prompt = 0;
        }
        if (flag == 1 && i > 10) {
            Draw_Picture_To_Bitmap(selection_highlight, work_picture_buf1);
            if ((i - 11) * 10 < 100) {
                Dissolve_Bitmap(work_picture_buf1, (i - 11) * 10);
            }
            Draw_Bitmap(x2, y2, work_picture_buf1);
        }
        Draw_Picture(x2 - 4, y2 - 0xC, spell_animation);
        Show_Back_Page();
        Wait_Ticks_After_Mark(2);
    }
    g_CA52 = 1;
    Wait_For_Input();
}

