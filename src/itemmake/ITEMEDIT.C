/*
 * ITEMMAKE.EXE: the editor of the game's 250 premade magic items (ITEMDATA.LBX), with its start-up,
 * screens, controls and spell list.
 */
#include "TYPES.H"
#include "GAMEDEF.H"
/* The rest of the globals: from premade_items_used up, an older version of those in SCRNDEF.H and the
   other headers that WIZARDS.EXE and MAGIC.EXE share. */
char unused_world_tables_space[410];   /* where WIZARDS.EXE has path_cache through player_heroes (160 bytes
                                          more); never used here */
int screen_transition;   /* the next page flip, a TRANSITION_ constant */
char unused_turn_report_space[758];   /* the space of WIZARDS.EXE's random_events through
                                         global_spells_dissipated; never used here */
int transition_zoom_x;   /* screen x the zoom transition starts from */
int transition_zoom_y;   /* screen y the zoom transition starts from */
int transition_zoom_steps;   /* frames of the zoom transition */
int cur_screen;
int screen_space;   /* the current screen's pictures and sounds are loaded here */
int work_picture_buf;   /* a picture is decoded here to be recolored and drawn */
char unused_main_screen_pictures[106];   /* unused here: the space of WIZARDS.EXE's
                                            main_screen_background_picture through unused_998A, mostly
                                            Load_Main_Screen_Pictures' */
int show_frame_time;   /* nonzero: each page flip prints the timer ticks since the mark */
char unused_I1F8A[992];
int spell_book_picture;
char unused_city_spell_view_picture[2];   /* unused here: the space of WIZARDS.EXE's city_spell_view_picture */
int spell_list_prev_picture;
int spell_list_next_picture;
char unused_I1F36[76];
int warning_sound;
char unused_9416[4];
int button_click_sound;
int notice_realm_pictures[NUM_REALMS];   /* RESOURCE.LBX 51-55, picked by the player's most numerous spell books */
int item_pictures[230];   /* by Item_Data picture; 116 loaded from ITEMS.LBX */
struct Spell_Data far *spelldat_records;
char far *premade_items_used;   /* [250]: 1 once that ITEMDATA.LBX item has been given out */
char unused_I1D46[8];
int itemmake_item_glow_delay;   /* 0-1; itemmake_item_glow_step advances when it wraps to 0 */
int itemmake_item_glow_step;   /* 0-7, column of realm_glow_colors */
struct Item_Data far *item_data;
int cur_item;   /* item_data index being edited, 0-249 */
int first_spell_entry;   /* embeddable_spells index of the spell list's first entry, by pages */
int item_cost;
int column_lengths[3];   /* entries in each column, gaps included */
int chosen_powers[MAX_ITEM_POWERS];   /* ITEM_POWER_ numbers */
int num_chosen_powers;
int done_button_picture;
int item_picture;
int unused_spell_embedded;
int third_column_scroll;   /* first power shown of the third column */
int chosen_spell_entry;   /* 0-25 on the spell list's page; -1 none */
int item_picture_buf;
int type_buttons[10];
int done_button;
int scroll_down_button;
int scroll_up_button;
int next_picture_button;
int up_arrow_picture;
int down_arrow_picture;
int power_fields[ITEM_POWER_RECORDS];
int name_field;
int prev_picture_button;
int left_arrow_picture;
int right_arrow_picture;
int num_embeddable_spells;
char item_name[100];
struct Item_Power_Record *item_power_records;
int *listed_powers;   /* ITEM_POWER_ numbers by column */
int *listed_power_selected;   /* 1 where the power at the same place in listed_powers is chosen */
int *type_pictures;
int *selected_type_pictures;
unsigned char *embeddable_spells;   /* spelldat_records indices */
int charges_picture;
int charges_button_pictures[4];
int next_item_button;
int prev_item_button;
struct Item_Record shown_item;
#include "GLOBALS.H"
struct Mouse_Region standard_mouse_regions[4] = {
    {CURSOR_HAND, 0, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1},
    {CURSOR_NONE, 0, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1},
    {CURSOR_HAND, 0, 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1},
    {CURSOR_MOVE, 4, 0, 0, 319, 158}
};
char unused_bit_masks[6] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20};
char *retort_names[NUM_RETORTS] = {"Alchemy", "Warlord", "Chaos Mastery", "Nature Mastery",
    "Sorcery Mastery", "Infernal Power", "Divine Power", "Sage Master", "Channeler", "Myrran", "Archmage",
    "Mana Focusing", "Node Mastery", "Famous", "Runemaster", "Conjurer", "Charismatic", "Artificer"};
int random_events_on = 1;
unsigned char realm_glow_colors[5][8][8] =
    {{"-,+*)*+,", ",+*)*+,-", "+*)*+,-,", "*)*+,-,+", ")*+,-,+*", "*+,-,+*)", "+,-,+*)*", ",-,+*)*+"},
    {"$#\"! !\"#", "#\"! !\"#$", "\"! !\"#$#", "! !\"#$#\"", " !\"#$#\"!", "!\"#$#\"! ", "\"#$#\"! !",
    "#$#\"! !\""},
    {{11, 12, 13, 14, 15, 14, 13, 12}, {12, 13, 14, 15, 14, 13, 12, 11}, {13, 14, 15, 14, 13, 12, 11, 12},
    {14, 15, 14, 13, 12, 11, 12, 13}, {15, 14, 13, 12, 11, 12, 13, 14}, {14, 13, 12, 11, 12, 13, 14, 15},
    {13, 12, 11, 12, 13, 14, 15, 14}, {12, 11, 12, 13, 14, 15, 14, 13}},
    {"DCBA@ABC", "CBA@ABCD", "BA@ABCDC", "A@ABCDCB", "@ABCDCBA", "ABCDCBA@", "BCDCBA@A", "CDCBA@AB"},
    {"dcba`abc", "cba`abcd", "ba`abcdc", "a`abcdcb", "`abcdcba", "abcdcba`", "bcdcba`a", "cdcba`ab"}};
int item_type_bit = 1;   /* 1 << the edited item's type (sword 0 ... plate mail 9) */
char item_editor_text_colors[4] = {0x11, 0x09, 0x08, 0x08};   /* font colors of the name field, cost and item number */
/* one color per row of the name field's cursor */
char item_name_cursor_colors[16] = {
    0xB1, 0xB2, 0xB3, 0xB4, 0xB1, 0xB2, 0xB3, 0xB4,
    0xB1, 0xB2, 0xB3, 0xB4, 0xB1, 0xB2, 0xB3, 0xB4
};

/* ITEMMAKE.EXE's start: reads CONFIG.MOM and MAGIC.SET, starts the sound drivers, loads ITEMDATA.LBX's
   250 premade items through the item editor, runs the editor and writes the items back. */
void far main(void)
{
    int picture;
    int itemdata_file;
    int file;
    int save_number;
    int music_io;
    int music_irq;
    int digi_drv;
    int digi_io;
    int digi_irq;
    int digi_dma;
    char file_name[40];
    char found_name[30];  /* also the save number's digits */
    register int music_drv;
    register int music_dma;

    reserved_emm_left = 0x9E;
    if (!Find_File("CONFIG.MOM", found_name))
        Quit_With_Message("Run INSTALL to configure MASTER OF MAGIC.\n\n");
    file = fopen("CONFIG.MOM", "rb");
    fread(&sound_config, sizeof(sound_config), 1, file);
    fclose(file);
    Load_Game_Settings();
    /* CONFIG.MOM's music card goes to the music driver and its other card to the digi driver. Each CARD_ code
       becomes a DRIVER_ number; a -1 setting lets the driver find its own. */
    /* LATENT BUG: a card code not listed here would start the sound drivers with a stray driver number.
       Only the switch's cases set music_drv (and below, digi_drv); INSTALL writes no other code. */
    music_io = sound_config.music_io;
    music_irq = sound_config.music_irq;
    music_dma = -1;
    switch (sound_config.music_driver) {
    case CARD_NONE: music_drv = DRIVER_NONE; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_PC_SPEAKER: music_drv = DRIVER_PC_SPEAKER; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_ADLIB: music_drv = DRIVER_ADLIB; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_SOUND_BLASTER: music_drv = DRIVER_SOUND_BLASTER; music_irq = -1; music_dma = -1; break;
    case CARD_SB_PRO_EARLY: music_drv = DRIVER_SB_PRO_EARLY; music_irq = -1; music_dma = -1; break;
    case CARD_SB_PRO_LATER: music_drv = DRIVER_SB_PRO_LATER; music_irq = -1; music_dma = -1; break;
    case CARD_PRO_AUDIO: music_drv = DRIVER_PRO_AUDIO; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_PRO_AUDIO_PLUS: music_drv = DRIVER_PRO_AUDIO_PLUS; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_ADLIB_GOLD: music_drv = DRIVER_ADLIB_GOLD; music_io = -1; music_irq = -1; music_dma = -1; break;
    case CARD_MT32: music_drv = DRIVER_MT32; music_dma = -1; break;
    case CARD_LAPC1: music_drv = DRIVER_MT32; music_dma = -1; break;
    case CARD_GENERAL_MIDI: music_drv = DRIVER_GENERAL_MIDI; music_dma = -1; break;
    }
    if (music_drv >= DRIVER_MT32) {
        DOS_Print_String("Initializing Roland Drivers...$");
        Mark_Time();
        Wait_Ticks_After_Mark(2);
    }
    digi_io = sound_config.digi_io;
    digi_irq = sound_config.digi_irq;
    digi_dma = sound_config.digi_dma;
    switch (sound_config.digi_driver) {
    case CARD_NONE: digi_drv = DRIVER_NONE; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_PC_SPEAKER: digi_drv = DRIVER_PC_SPEAKER; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_ADLIB: digi_drv = DRIVER_NONE; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_SOUND_BLASTER: digi_drv = DRIVER_SOUND_BLASTER; break;
    case CARD_SB_PRO_EARLY: digi_drv = DRIVER_SB_PRO_EARLY; break;
    /* the music driver gets this card's IRQ and DMA */
    case CARD_SB_PRO_LATER: digi_drv = DRIVER_SB_PRO_LATER; music_irq = digi_irq; music_dma = digi_dma; break;
    case CARD_PRO_AUDIO: digi_drv = DRIVER_PRO_AUDIO; digi_io = -1; break;
    case CARD_PRO_AUDIO_PLUS: digi_drv = DRIVER_PRO_AUDIO_PLUS; digi_io = -1; break;
    case CARD_ADLIB_GOLD: digi_drv = DRIVER_ADLIB_GOLD; break;
    case CARD_MT32: digi_drv = DRIVER_MT32; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_LAPC1: digi_drv = DRIVER_MT32; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    case CARD_GENERAL_MIDI: digi_drv = DRIVER_GENERAL_MIDI; digi_io = -1; digi_irq = -1; digi_dma = -1; break;
    }
    if (music_drv == DRIVER_ADLIB)
        digi_drv = DRIVER_ADLIB;
    /* moot: settings.sound_mode is set to 2 below */
    if (settings.sound_mode > PLAY_MUSIC_AND_SOUNDS || settings.sound_mode < PLAY_NOTHING)
        settings.sound_mode = PLAY_NOTHING;
    settings.input_mode = INPUT_MOUSE;
    /* A save slot whose SAVEn.GAM is gone is freed and its name cleared, in MAGIC.SET too. */
    for (save_number = 1; save_number < NUM_SAVE_SLOTS + 1; save_number++) {
        if (settings.save_slot_used[save_number - 1] != 0) {
            itoa(save_number, found_name, 10);
            strcpy(file_name, "SAVE");
            strcat(file_name, found_name);
            strcat(file_name, ".GAM");
            Find_File(file_name, found_name);
            if (found_name[0] == 0) {
                settings.save_slot_used[save_number - 1] = 0;
                strcpy(settings.save_game_names[save_number - 1], "");
                file = fopen("MAGIC.SET", "wb");
                fwrite(&settings, sizeof(settings), 1, file);
                fclose(file);
            }
        }
    }
    settings.input_mode = INPUT_MOUSE;
    settings.sound_mode = PLAY_MUSIC_AND_SOUNDS;
    Init_Graphics_Sound_And_Input(settings.input_mode, settings.sound_mode, "FONTS.LBX", music_drv, music_io,
        music_irq, music_dma, digi_drv, digi_io, digi_irq, digi_dma);
    Disable_Cancel();
    Load_LBX_To_Reserved_EMM("RESOURCE.LBX");
    Load_LBX_To_Reserved_EMM("SPEcial2.LBX");
    Load_Item_Editor_Sounds();
    Load_Spell_List_Pictures();
    spelldat_records = (struct Spell_Data far *)Segment_To_Far_Pointer(Load_LBX_Records("SPELLDAT.LBX",
        0, 0, 212, 36));
    screen_space = Allocate_Far_Space(0x1068);
    work_picture_buf = Allocate_Far_Space(100);
    Load_Palette(0, -1);
    Build_Remap_Tables();
    for (picture = 0; picture < NUM_ITEM_PICTURES; picture++)
        item_pictures[picture] = Load_LBX_Entry("ITEMS.LBX", picture);
    Set_Mouse_Regions(1, &standard_mouse_regions[0]);
    item_data = (struct Item_Data far *)Segment_To_Far_Pointer(Allocate_Far_Space(0x36D));
    Init_Item_Editor();
    itemdata_file = DOS_Open_File("ITEMDATA.LBX", "r");
    DOS_Seek_File(itemdata_file, 0x224L, 0);
    DOS_Read_File(item_data, sizeof(struct Item_Data), NUM_PREMADE_ITEMS, itemdata_file);
    DOS_Close_File(itemdata_file);
    for (cur_item = 0; cur_item < NUM_PREMADE_ITEMS; cur_item++) {
        Load_Edited_Item();
        Store_Edited_Item();
    }
    Run_Item_Editor();
    itemdata_file = DOS_Open_File("ITEMDATA.LBX", "r+");
    DOS_Seek_File(itemdata_file, 0x224L, 0);
    DOS_Write_File(item_data, sizeof(struct Item_Data), NUM_PREMADE_ITEMS, itemdata_file);
    DOS_Close_File(itemdata_file);
    Quit_With_Memory_Report();
}

/* Loads the embed spell list's pictures: its background (SPECIAL2.LBX entry 34) and its previous
   and next page arrows (35, 36). */
void far Load_Spell_List_Pictures(void)
{
    spell_book_picture = Load_LBX_Entry("special2.LBX", 34);
    spell_list_prev_picture = Load_LBX_Entry("special2.LBX", 35);
    spell_list_next_picture = Load_LBX_Entry("special2.LBX", 36);
}

/*
 * Sets up the item editor: allocates its power lists, loads the 67 item powers of ITEMPOW.LBX,
 * draws its background (SPELLSCR.LBX entry 13) and keeps it on page 2, and loads its buttons.
 */
void far Init_Item_Editor(void)
{
    int background_picture;
    int i;

    item_power_records = Near_Allocate_First(ITEM_POWER_RECORDS * sizeof(struct Item_Power_Record));
    listed_powers = Near_Allocate_Next(EDITOR_POWER_ENTRIES * sizeof(int));
    listed_power_selected = Near_Allocate_Next(EDITOR_POWER_ENTRIES * sizeof(int));
    type_pictures = Near_Allocate_Next(NUM_ITEM_TYPES * sizeof(int));
    selected_type_pictures = Near_Allocate_Next(NUM_ITEM_TYPES * sizeof(int));
    embeddable_spells = Near_Allocate_Next(130);
    Load_LBX_Records_To_Buffer("ITEMPOW.LBX", 0, item_power_records, 0, ITEM_POWER_RECORDS,
        sizeof(struct Item_Power_Record));
    background_picture = Load_LBX_Entry_Into_Space("SPELLSCR.LBX", 13, screen_space);
    Set_Draw_To_Back_Page();
    Draw_Picture(0, 0, background_picture);
    Apply_Palette();
    Save_Back_Page_To_Page_2();
    Set_Draw_To_Shown_Page();
    done_button_picture = Load_LBX_Entry_Into_Space("SPELLSCR.LBX", 24, screen_space);
    for (i = 0; i < NUM_ITEM_TYPES; i++)
        type_pictures[i] = Append_LBX_Entry_To_Space("SPELLSCR.LBX", i + 14, screen_space);
    for (i = 0; i < NUM_ITEM_TYPES; i++)
        selected_type_pictures[i] = Append_LBX_Entry_To_Space("SPELLSCR.LBX", i + 25, screen_space);
    left_arrow_picture = Append_LBX_Entry_To_Space("SPELLSCR.LBX", 35, screen_space);
    right_arrow_picture = Append_LBX_Entry_To_Space("SPELLSCR.LBX", 36, screen_space);
    charges_picture = Append_LBX_Entry_To_Space("SPELLSCR.LBX", 37, screen_space);
    for (i = 0; i < MAX_ITEM_CHARGES; i++)
        charges_button_pictures[i] = Append_LBX_Entry_To_Space("SPELLSCR.LBX", i + 38, screen_space);
    up_arrow_picture = Append_LBX_Entry_To_Space("SPELLSCR.LBX", 43, screen_space);
    down_arrow_picture = Append_LBX_Entry_To_Space("SPELLSCR.LBX", 44, screen_space);
    item_picture_buf = Allocate_Next_Space_Block(screen_space, 30);
    unused_spell_embedded = 0;
}

/*
 * Draws the item editor screen: the three columns of item powers, chosen ones lit, a bonus as
 * "+n" right-aligned before its word, the embedded spell with its charges; the cost, the item
 * number and the item's glowing picture.
 */
void far Draw_Item_Editor(void)
{
    int column, n, y, x;   /* n: first a column counter, then the x after a drawn string */
    char chosen_colors[4] = {0, 0xB1, 0xB2, 0xB3};
    char unchosen_colors[4] = {0, 0x1F, 0x1D, 0x1C};
    char number_text[6];
    int first_shown;
    char item_number_text[20];
    char spell_name[20];
    register int i, first;   /* first: listed_powers index of the column's first entry */

    Restore_Back_Page_From_Page_2();
    for (column = 0; column < 3; column++) {
        first = 0;
        for (n = 0; n < column; n++)
            first += column_lengths[n];
        if (listed_powers[first] == POWER_LIST_GAP && column != 2)
            y = 36;
        else
            y = 41;
        x = column * 85 + 10;
        first_shown = 0;
        if (column == 2) {
            x += 17;
            first_shown = third_column_scroll;
        }
        /* the third column shows EDITOR_POWER_ROWS powers from third_column_scroll on */
        for (i = first_shown; i < column_lengths[column] && (i - first_shown < EDITOR_POWER_ROWS || column != 2); i++) {
            if (listed_powers[i + first] == POWER_LIST_GAP) {
                y += 3;
                continue;
            }
            /* each name is drawn twice, with the shadow up and then down */
            if (listed_power_selected[i + first] == 1) {
                Set_Text_Shadow_Color(0x12);
                Set_Font_Colors(3, chosen_colors);
                Set_Font_Style_Shadow_Up(3, COLOR_SET_CUSTOM, 0, 0);
                if (listed_powers[i + first] == ITEM_POWER_CHARGES) {
                    Far_String_Copy(spell_name, 0, spelldat_records[item_data[cur_item].spell].name);
                    n = Draw_String(x, y, spell_name);
                    n = Draw_String(n, y, " x");
                    Draw_Number(n, y, item_data[cur_item].charges);
                } else if (column != 2) {
                    /* a bonus: its "+n" (characters 0-2) right-aligned, then the rest */
                    item_power_records[listed_powers[i + first]].name[3] = 0;
                    Draw_String_Right(x + 10, y, item_power_records[listed_powers[i + first]].name);
                    Draw_String(x + 14, y, item_power_records[listed_powers[i + first]].name + 4);
                    item_power_records[listed_powers[i + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, item_power_records[listed_powers[i + first]].name);
                }
                Set_Text_Shadow_Color(0x10);
                Set_Font_Colors(3, chosen_colors);
                Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0, 0);
                if (listed_powers[i + first] == ITEM_POWER_CHARGES) {
                    Far_String_Copy(spell_name, 0, spelldat_records[item_data[cur_item].spell].name);
                    n = Draw_String(x, y, spell_name);
                    n = Draw_String(n, y, " x");
                    Draw_Number(n, y, item_data[cur_item].charges);
                } else if (column != 2) {
                    item_power_records[listed_powers[i + first]].name[3] = 0;
                    Draw_String_Right(x + 10, y, item_power_records[listed_powers[i + first]].name);
                    Draw_String(x + 14, y, item_power_records[listed_powers[i + first]].name + 4);
                    item_power_records[listed_powers[i + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, item_power_records[listed_powers[i + first]].name);
                }
            } else {
                Set_Text_Shadow_Color(0x12);
                Set_Font_Colors(3, unchosen_colors);
                Set_Font_Style_Shadow_Up(3, COLOR_SET_CUSTOM, 0, 0);
                if (column != 2) {
                    item_power_records[listed_powers[i + first]].name[3] = 0;
                    Draw_String_Right(x + 10, y, item_power_records[listed_powers[i + first]].name);
                    Draw_String(x + 14, y, item_power_records[listed_powers[i + first]].name + 4);
                    item_power_records[listed_powers[i + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, item_power_records[listed_powers[i + first]].name);
                }
                Set_Text_Shadow_Color(0x10);
                Set_Font_Colors(3, unchosen_colors);
                Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 0, 0);
                if (column != 2) {
                    item_power_records[listed_powers[i + first]].name[3] = 0;
                    Draw_String_Right(x + 10, y, item_power_records[listed_powers[i + first]].name);
                    Draw_String(x + 14, y, item_power_records[listed_powers[i + first]].name + 4);
                    item_power_records[listed_powers[i + first]].name[3] = ' ';
                } else {
                    Draw_String(x, y, item_power_records[listed_powers[i + first]].name);
                }
            }
            y += 11;
        }
    }
    Set_Font_Colors(3, item_editor_text_colors);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM, 4, 4);
    Set_Text_Shadow_Color(0x11);
    x = Draw_String(198, 185, "Cost: ");
    x = Draw_Number(x - 1, 185, item_cost);
    strcpy(item_number_text, "Item #");
    itoa(cur_item + 1, number_text, 10);
    strcat(item_number_text, number_text);
    Draw_String_Centered(85, 23, item_number_text);
    Far_Copy((void far *)&shown_item, &item_data[cur_item], sizeof(struct Item_Record));
    Draw_Glowing_Item_Picture(item_picture_buf);
    Draw_Bitmap(6, 5, item_picture_buf);
    Step_Item_Glow();
}

/* Makes the edited item's name from its type and chosen powers, as "+2 Sword of Flight" or
   "Staff of Fireball x3"; picture, the item's ITEMS.LBX picture, tells a Misc item's kind.
   Returns its own stack buffer, which the caller copies at once. */
char *far Make_Item_Name(int picture)
{
    int item_type, value, powers[MAX_ITEM_POWERS], has_bonus;   /* value: first the type bit, then the highest power */
    char num_text[10];
    char *type_names[16];
    char name[30];
    char *group_names[7] = {"Strength", "Accuracy", "Defense", "Wizardry", "Power",
        "Speed", "Protection"};
    char spell_name[20];
    register int i;

    type_names[0] = "Amulet"; type_names[1] = "Ring"; type_names[2] = "Cloak";
    type_names[3] = "Gauntlet"; type_names[4] = "Helm"; type_names[5] = "Orb";
    type_names[6] = "Sword"; type_names[7] = "Mace"; type_names[8] = "Axe";
    type_names[9] = "Bow"; type_names[10] = "Staff"; type_names[11] = "Wand";
    type_names[12] = "Misc"; type_names[13] = "Shield"; type_names[14] = "Chain Mail";
    type_names[15] = "Plate Mail";
    value = item_type_bit;
    item_type = 0;
    while (value > 1) { item_type++; value = value >> 1; }
    for (i = 0; i < MAX_ITEM_POWERS; i++) powers[i] = chosen_powers[i];
    has_bonus = 0;
    /* a weapon's Attack bonus (ITEM_POWER_ATTACK) or an armor's Defense bonus (ITEM_POWER_DEFENSE) leads: "+n " */
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (powers[i] > -1 && powers[i] < ITEM_POWER_DEFENSE && item_type < ITEM_MISC) {
            strcpy(name, "+");
            itoa(powers[i] + 1, num_text, 10);
            strcat(name, num_text);
            strcat(name, " ");
            strcat(name, type_names[item_type + 6]);
            powers[i] = NO_ITEM_POWER; has_bonus = 1; break;
        }
    }
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (powers[i] > ITEM_POWER_DEFENSE - 1 && powers[i] < ITEM_POWER_TO_HIT && item_type > ITEM_MISC) {
            strcpy(name, "+");
            itoa(powers[i] - (ITEM_POWER_DEFENSE - 1), num_text, 10);
            strcat(name, num_text);
            strcat(name, " ");
            strcat(name, type_names[item_type + 6]);
            powers[i] = NO_ITEM_POWER; has_bonus = 1; break;
        }
    }
    if (has_bonus != 1) {
        /* LATENT BUG: a Misc item's name would begin with a string read through a stray stack
           word. Its pictures, 72-106, give type_names indices 16-33, past the array's 16;
           Run_Item_Editor never makes a name, as name_edited stays 1. */
        if (item_type == ITEM_MISC) strcpy(name, type_names[(picture - 39) / 2]);
        else strcpy(name, type_names[item_type + 6]);
    }
    /* the highest other power gives "of ...": a bonus its group's word, ITEM_POWER_CHARGES the embedded spell */
    value = -1;
    for (i = 0; i < MAX_ITEM_POWERS; i++) if (powers[i] > value) value = powers[i];
    if (value > -1) {
        strcat(name, " of ");
        if (value >= ITEM_POWER_SPELLS) {
            if (value == ITEM_POWER_CHARGES) {
                Far_String_Copy(spell_name, 0, spelldat_records[item_data[cur_item].spell].name);
                strcat(name, spell_name);
                if (strlen(name) < 25) {
                    strcat(name, " x");
                    itoa(item_data[cur_item].charges, num_text, 10);
                    strcat(name, num_text);
                }
            } else strcat(name, item_power_records[value].name);
        } else strcat(name, group_names[item_power_records[value].group]);
    }
    /* too long for the name field: drop the "+n " */
    if (has_bonus == 1 && strlen(name) > ITEM_NAME_WIDTH)
        for (i = 0; i < 3; i++) Near_Delete_Record(0, name, 1, 30);
    return name;
}

/* Returns the edited item's cost in mana: its type's base cost plus each chosen power's, an
   embedded spell's being 20 times its casting cost per charge. */
int far Calculate_Item_Cost(void)
{
    int bit, item_type;
    int base_costs[NUM_ITEM_TYPES] = {100, 100, 100, 100, 300, 200, 50, 100, 100, 300};
    register int i, cost;

    bit = item_type_bit;
    item_type = 0;
    while (bit > 1) { item_type++; bit = bit >> 1; }
    cost = base_costs[item_type];
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (chosen_powers[i] > -1) {
            if (chosen_powers[i] == ITEM_POWER_CHARGES)
                cost += spelldat_records[item_data[cur_item].spell].cost * item_data[cur_item].charges * 20;
            /* BUG: a Misc item's bonuses are not doubled in its cost, so the item maker saves
               every Misc item that has one with too low a cost. The test reads bit, which the loop
               above has shifted down to 1, where item_type == ITEM_MISC was meant, as the game's
               Calc_Item_Cost has it. */
            else if (bit == 6 && chosen_powers[i] < ITEM_POWER_SPELLS)
                cost += item_power_records[chosen_powers[i]].cost * 2;
            else
                cost += item_power_records[chosen_powers[i]].cost;
        }
    }
    return cost;
}

/* Lists in embeddable_spells the spells that may be embedded in an item, taking 40 from each of
   the five realms and Arcane, and counts them in num_embeddable_spells. */
void far List_Embeddable_Spells(void)
{
    int index, unused;
    unsigned char spell;
    register int realm;

    num_embeddable_spells = 0;
    /* BUG: the embed spell list may end with entries that are no spells, named with stray bytes.
       The loop takes 40 spells from each realm, but Arcane has only 14 (201-214) and main loads only
       SPELLDAT.LBX records 0-211, so spells 212-240 (the last three Arcane spells and 26 that do not
       exist) are read from the memory past the records, and each whose byte read as eligibility is
       below 1 is listed. */
    for (realm = 0; realm < NUM_REALMS; realm++) {
        for (index = 0; index < SPELLS_PER_REALM; index++) {
            unused = 0;
            spell = realm * SPELLS_PER_REALM + index + 1;
            if (spelldat_records[spell].eligibility < ELIGIBILITY_OVERLAND_ONLY) {
                embeddable_spells[num_embeddable_spells] = spell;
                num_embeddable_spells++;
            }
        }
    }
}

/* Sets up the item editor's controls: the name field, the ten item type buttons (the edited
   type's lit), Done, the picture and item arrows, the scroll arrows and a click area per power. */
void far Add_Item_Editor_Controls(void)
{
    int i, first, x, y, width;   /* first: listed_powers index of the column's first entry */
    register int column, j;

    Clear_Controls();
    Set_Font_Colors(1, item_editor_text_colors);
    Set_Font(1, COLOR_SET_CUSTOM, 4, 4);
    Set_Text_Background_Color(0x11);
    name_field = Add_Text_Entry(30, 13, 118, item_name, ITEM_NAME_WIDTH, 0, 0, 0, item_name_cursor_colors,
        "", -1);
    for (i = 0; i < NUM_ITEM_TYPES; i++) {
        if ((1 << i) == item_type_bit)
            type_buttons[i] = Add_Button(156 + (i % 5) * 33, 3 + (i / 5) * 15, "",
                selected_type_pictures[i], "", -1);
        else
            type_buttons[i] = Add_Button(156 + (i % 5) * 33, 3 + (i / 5) * 15, "",
                type_pictures[i], "", -1);
    }
    done_button = Add_Button(281, 180, "", done_button_picture, HOTKEY_ESC, -1);
    prev_picture_button = Add_Button(4, 24, "", left_arrow_picture, "", -1);
    next_picture_button = Add_Button(17, 24, "", right_arrow_picture,
        "", -1);
    prev_item_button = Add_Button(45, 24, "", left_arrow_picture, "", -1);
    next_item_button = Add_Button(117, 24, "", right_arrow_picture, "", -1);
    scroll_up_button = Add_Button(305, 40, "", up_arrow_picture, "", -1);
    scroll_down_button = Add_Button(305, 165, "", down_arrow_picture,
        "", -1);
    for (j = 0; j < ITEM_POWER_RECORDS; j++) power_fields[j] = NO_CONTROL;
    /* laid out as Draw_Item_Editor draws them; the third column's areas stand for whichever
       powers it shows scrolled */
    for (column = 0; column < 3; column++) {
        first = 0;
        for (j = 0; j < column; j++) first += column_lengths[j];
        if (listed_powers[first] == POWER_LIST_GAP && column != 2) y = 36; else y = 41;
        x = column * 85 + 10;
        if (column == 2) x += 17;
        for (i = 0; i < column_lengths[column] && (i < EDITOR_POWER_ROWS || column != 2); i++) {
            if (listed_powers[i + first] == POWER_LIST_GAP) {
                power_fields[i + first] = NO_CONTROL;
                y += 3;
            } else {
                if (column != 2) width = 78; else width = 98;
                power_fields[i + first] = Add_Click_Area(x, y - 2, x + width, y + 7, "", -1);
                y += 11;
            }
        }
    }
}

/*
 * Runs the item editor over the 250 items: steps between items and pictures, switches item type,
 * toggles powers (one per group, at most four, a spell via Choose_Spell_To_Embed), keeps the cost current, and
 * returns it once Done is clicked.
 */
int far Run_Item_Editor(void)
{
    /* value: a counter, the type bit or the chosen spell */
    int i, group, input, done, name_edited, removed, value, item_type, scroll, unused;

    /* by item type */
    struct { int first, count; } picture_ranges[10] = {
        {0, 9},
        {9, 11},
        {20, 9},
        {29, 9},
        {38, 9},
        {107, 9},
        {72, 35},
        {62, 10},
        {47, 8},
        {55, 7}
    };
    register int j;
    third_column_scroll = 0;
    first_spell_entry = 0;
    cur_item = 0;
    unused = 0;
    /* set here and never cleared, so the name is never made from the powers: the editor keeps
       the names the items have */
    name_edited = 1;
    for (value = 0; value < EDITOR_POWER_ENTRIES; value++) listed_power_selected[value] = 0;
    List_Item_Powers();
    Load_Edited_Item();
    value = item_type_bit;
    item_type = 0;
    while (value > 1) { item_type++; value = value >> 1; }
    Set_Redraw_Routine(Draw_Item_Editor, 2);
    screen_transition = TRANSITION_DISSOLVE;
    done = 0;
    item_cost = Calculate_Item_Cost();
    Add_Item_Editor_Controls();
    while (done == 0) {
        input = Get_Input();
        if (input == done_button) done = 1;
        if (input == prev_item_button && cur_item > 0) {
            cur_item--;
            Load_Edited_Item();
        }
        if (input == next_item_button && cur_item < NUM_PREMADE_ITEMS - 1) {
            cur_item++;
            Load_Edited_Item();
        }
        /* the first two columns' click areas, then the third's, which stand for the powers
           shown from third_column_scroll on */
        for (i = 0; i < column_lengths[0] + column_lengths[1] + EDITOR_POWER_ROWS; i++) {
            if (i >= column_lengths[0] + column_lengths[1]) scroll = third_column_scroll; else scroll = 0;
            if (power_fields[i] == input) {
                /* unchoose the other powers of its group; POWER_GROUP_FREE's do not exclude each other */
                if (item_power_records[listed_powers[i + scroll]].group != POWER_GROUP_FREE) {
                    group = item_power_records[listed_powers[i + scroll]].group;
                    /* LATENT BUG: choosing an item power could leave another power of its group
                       chosen with it. A gap's -1 in listed_powers reads the group of
                       item_power_records[-1], a byte of near_buffer's message text; were it the
                       clicked power's group, the first search would stop at an earlier gap and the
                       second at the power after it. That byte is 0, the Attack bonuses' group,
                       which is listed first, before any gap, so the search passes the gaps. */
                    for (value = 0; item_power_records[listed_powers[value]].group != group; value++);
                    for (; item_power_records[listed_powers[value]].group == group; value++) {
                        if (i + scroll != value) {
                            if (listed_power_selected[value] > 0) {
                                num_chosen_powers--;
                                for (j = 0; j < MAX_ITEM_POWERS; j++) {
                                    if (chosen_powers[j] == listed_powers[value]) {
                                        item_data[cur_item].powers = item_data[cur_item].powers
                                            & ~item_power_records[listed_powers[value]].power_bit;
                                        Near_Delete_Record(j, chosen_powers, sizeof(int), MAX_ITEM_POWERS);
                                        chosen_powers[MAX_ITEM_POWERS - 1] = NO_ITEM_POWER;
                                    }
                                }
                            }
                            listed_power_selected[value] = 0;
                        }
                    }
                }
                /* a chosen power clicked again is removed */
                for (j = 0; j < MAX_ITEM_POWERS; j++) {
                    if (chosen_powers[j] == listed_powers[i + scroll]) {
                        /* BUG: an embedded spell clicked off stays in the item: it is saved with
                           the spell and its charges, and shows the spell chosen again when next
                           loaded. Removing a power clears only its power_bit and chosen_powers
                           entry, not item_data[cur_item].spell and .charges, which
                           Store_Edited_Item keeps. */
                        item_data[cur_item].powers =
                            item_data[cur_item].powers & ~item_power_records[listed_powers[i + scroll]].power_bit;
                        Near_Delete_Record(j, chosen_powers, sizeof(int), MAX_ITEM_POWERS);
                        chosen_powers[MAX_ITEM_POWERS - 1] = NO_ITEM_POWER;
                        num_chosen_powers--;
                        value = 1 - listed_power_selected[i + scroll];
                        listed_power_selected[i + scroll] = value;
                        removed = 1;
                    }
                }
                if (num_chosen_powers == MAX_ITEM_POWERS)
                    Show_Warning("Only four powers may be enchanted into an item");
                /* LATENT BUG: the editor's first power click would leave the power unchosen were
                   there a 1 on the stack where removed lies. removed is set only by a removal above
                   or the clearing after each click, so the first click reads the word main's loop of
                   Load_Edited_Item and Store_Edited_Item left there: item_name's address, which they
                   pass to Far_String_Copy, never 1. */
                else if (removed != 1) {
                    if (listed_powers[i + scroll] == ITEM_POWER_CHARGES) {
                        List_Embeddable_Spells();
                        value = Choose_Spell_To_Embed();
                        if (value > SPELL_NONE) {
                            item_data[cur_item].spell = value;
                            unused_spell_embedded = 1;
                            chosen_powers[num_chosen_powers] = listed_powers[i + scroll];
                            num_chosen_powers++;
                            listed_power_selected[i + scroll] = 1 - listed_power_selected[i + scroll];
                        } else {
                            item_data[cur_item].charges = 0;
                            item_data[cur_item].spell = SPELL_NONE;
                            unused_spell_embedded = 0;
                        }
                        Set_Redraw_Routine(Draw_Item_Editor, 2);
                    } else {
                        chosen_powers[num_chosen_powers] = listed_powers[i + scroll];
                        num_chosen_powers++;
                        listed_power_selected[i + scroll] = 1 - listed_power_selected[i + scroll];
                    }
                }
                removed = 0;
                if (name_edited == 0) strcpy(item_name, Make_Item_Name(item_picture), 0);
                item_cost = Calculate_Item_Cost();
            }
        }
        /* a new item type: its first picture, its powers listed, the chosen powers it allows kept */
        for (i = 0; i < NUM_ITEM_TYPES; i++) {
            if (type_buttons[i] == input) {
                item_type_bit = 1 << i;
                value = item_type_bit;
                item_type = 0;
                while (value > 1) { item_type++; value = value >> 1; }
                item_picture = picture_ranges[item_type].first;
                item_data[cur_item].picture = item_picture;
                List_Item_Powers();
                third_column_scroll = 0;
                /* a chosen power still listed is marked by adding 100 */
                for (value = 0; value < column_lengths[0] + column_lengths[1] + column_lengths[2]; value++) {
                    listed_power_selected[value] = 0;
                    for (j = 0; j < MAX_ITEM_POWERS; j++) {
                        if (listed_powers[value] == chosen_powers[j]) {
                            chosen_powers[j] += POWER_STILL_LISTED;
                            listed_power_selected[value] = 1;
                        }
                    }
                }
                /* BUG: an embedded spell that the new item type does not allow stays in the item:
                   it is saved with the spell and its charges, and has it chosen again when next
                   loaded. Dropping ITEM_POWER_CHARGES from chosen_powers here leaves item_data[cur_item].spell
                   and .charges set. */
                for (j = 0; j < MAX_ITEM_POWERS; j++) {
                    if (chosen_powers[j] < POWER_STILL_LISTED) {
                        if (chosen_powers[j] > -1) {
                            item_data[cur_item].powers =
                                item_data[cur_item].powers & ~item_power_records[chosen_powers[j]].power_bit;
                            Near_Delete_Record(j, chosen_powers, sizeof(int), MAX_ITEM_POWERS);
                            j--;
                            chosen_powers[MAX_ITEM_POWERS - 1] = NO_ITEM_POWER;
                            num_chosen_powers--;
                        }
                    } else {
                        chosen_powers[j] -= POWER_STILL_LISTED;
                    }
                }
                if (name_edited == 0) strcpy(item_name, Make_Item_Name(item_picture), 0);
                item_cost = Calculate_Item_Cost();
                break;
            }
        }
        if (input == name_field) name_edited = 1;
        if (input == scroll_up_button && third_column_scroll > 0) third_column_scroll--;
        if (input == scroll_down_button && third_column_scroll + EDITOR_POWER_ROWS < column_lengths[2])
            third_column_scroll++;
        /* the picture arrows cycle through the item type's pictures; a Misc item's name follows its picture */
        if (input == prev_picture_button) {
            item_picture--;
            if (item_picture < picture_ranges[item_type].first)
                item_picture = item_picture + picture_ranges[item_type].count;
            if (item_type_bit == 1 << ITEM_MISC && name_edited == 0) strcpy(item_name, Make_Item_Name(item_picture), 0);
        }
        if (input == next_picture_button) {
            item_picture++;
            if (item_picture == picture_ranges[item_type].first + picture_ranges[item_type].count)
                item_picture = picture_ranges[item_type].first;
            if (item_type_bit == 1 << ITEM_MISC && name_edited == 0) strcpy(item_name, Make_Item_Name(item_picture), 0);
        }
        Add_Item_Editor_Controls();
        Store_Edited_Item();
        if (done == 0) {
            Set_Draw_To_Back_Page();
            Draw_Item_Editor();
            Draw_Controls();
            Show_Back_Page();
            screen_transition = TRANSITION_NONE;
        }
    }
    return item_cost;
}

/* Writes the editor's item back into its item_data record: name, picture, type and slot, cost,
   the bonuses and other chosen powers, spell books needed and whether it is an artifact. */
void far Store_Edited_Item(void)
{
    int item_type, spell, charges;
    int i;

    spell = item_data[cur_item].spell;
    charges = item_data[cur_item].charges;
    Far_Clear(&item_data[cur_item], sizeof(struct Item_Data));
    item_data[cur_item].spell = spell;
    item_data[cur_item].charges = charges;
    Far_String_Copy(item_data[cur_item].name, item_name, 0);
    i = item_type_bit;
    item_type = 0;
    while (i > 1) { item_type++; i = i >> 1; }
    for (i = 0; i < REALM_ARCANE; i++) item_data[cur_item].required_spell_books[i] = 0;
    /* BUG: the item maker saves each item's spell books needed under the wrong realms, and the game
       (Create_Random_Item) gives premade items out by those. required_spell_books is indexed here by
       the power's place among the chosen ones, i, not by its realm; and Flaming, the first of
       the ITEM_POWER_SPELLS, is left out. Fixed in CP 1.60. */
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (chosen_powers[i] > ITEM_POWER_SPELLS && item_data[cur_item].required_spell_books[i] <
            item_power_records[chosen_powers[i]].spell_books)
            item_data[cur_item].required_spell_books[i] = item_power_records[chosen_powers[i]].spell_books;
        if (chosen_powers[i] >= 0 && item_power_records[chosen_powers[i]].cost > 200)
            item_data[cur_item].artifact = 1;
    }
    item_data[cur_item].picture = item_picture;
    item_data[cur_item].type = item_type;
    item_data[cur_item].cost = item_cost;
    switch (item_type) {
    case ITEM_SWORD: case ITEM_MACE: case ITEM_AXE: item_data[cur_item].slot = ITEM_SLOT_SWORD; break;
    case ITEM_BOW: item_data[cur_item].slot = ITEM_SLOT_BOW; break;
    case ITEM_STAFF: case ITEM_WAND: item_data[cur_item].slot = ITEM_SLOT_STAVE; break;
    case ITEM_MISC: item_data[cur_item].slot = ITEM_SLOT_MISC; break;
    case ITEM_SHIELD: case ITEM_CHAIN_MAIL: case ITEM_PLATE_MAIL: item_data[cur_item].slot = ITEM_SLOT_ARMOR; break;
    }
    for (i = 0; i < MAX_ITEM_POWERS; i++) {
        if (chosen_powers[i] > -1) {
            if (chosen_powers[i] < ITEM_POWER_DEFENSE) item_data[cur_item].attack = chosen_powers[i] + 1;
            else if (chosen_powers[i] < ITEM_POWER_TO_HIT)
                item_data[cur_item].defense = chosen_powers[i] - (ITEM_POWER_DEFENSE - 1);
            else if (chosen_powers[i] < ITEM_POWER_MOVEMENT)
                item_data[cur_item].to_hit = chosen_powers[i] - (ITEM_POWER_TO_HIT - 1);
            else if (chosen_powers[i] < ITEM_POWER_RESISTANCE)
                item_data[cur_item].movement = chosen_powers[i] - (ITEM_POWER_MOVEMENT - 1);
            else if (chosen_powers[i] < ITEM_POWER_SPELL_SKILL)
                item_data[cur_item].resistance = chosen_powers[i] - (ITEM_POWER_RESISTANCE - 1);
            else if (chosen_powers[i] < ITEM_POWER_SPELL_SAVE)
                item_data[cur_item].spell_skill = (chosen_powers[i] - (ITEM_POWER_SPELL_SKILL - 1)) * 5;
            else if (chosen_powers[i] < ITEM_POWER_SPELLS)
                item_data[cur_item].spell_save = chosen_powers[i] - (ITEM_POWER_SPELL_SAVE - 1);
            else item_data[cur_item].powers = item_data[cur_item].powers |
                item_power_records[chosen_powers[i]].power_bit;
        }
    }
}

/* Loads item_data[cur_item] into the editor: its type, picture and name, its bonuses and powers
   as chosen_powers, the listed powers marked chosen, and its cost. */
void far Load_Edited_Item(void)
{
    int listed, j;
    int count, k;

    for (k = 0; k < MAX_ITEM_POWERS; k++) chosen_powers[k] = NO_ITEM_POWER;
    for (k = 0; k < EDITOR_POWER_ENTRIES; k++) listed_power_selected[k] = 0;
    count = 0;
    item_type_bit = 1 << item_data[cur_item].type;
    item_picture = item_data[cur_item].picture;
    Far_String_Copy(item_name, 0, item_data[cur_item].name);
    if (item_data[cur_item].attack > 0) chosen_powers[count++] = item_data[cur_item].attack - 1;
    if (item_data[cur_item].defense > 0)
        chosen_powers[count++] = item_data[cur_item].defense + (ITEM_POWER_DEFENSE - 1);
    if (item_data[cur_item].to_hit > 0) chosen_powers[count++] = item_data[cur_item].to_hit + (ITEM_POWER_TO_HIT - 1);
    if (item_data[cur_item].movement > 0)
        chosen_powers[count++] = item_data[cur_item].movement + (ITEM_POWER_MOVEMENT - 1);
    if (item_data[cur_item].resistance > 0)
        chosen_powers[count++] = item_data[cur_item].resistance + (ITEM_POWER_RESISTANCE - 1);
    if (item_data[cur_item].spell_skill > 0)
        chosen_powers[count++] = item_data[cur_item].spell_skill / 5 + (ITEM_POWER_SPELL_SKILL - 1);
    if (item_data[cur_item].spell_save > 0)
        chosen_powers[count++] = item_data[cur_item].spell_save + (ITEM_POWER_SPELL_SAVE - 1);
    for (k = ITEM_POWER_SPELLS; k < ITEM_POWER_CHARGES; k++)
        if (item_data[cur_item].powers & item_power_records[k].power_bit) chosen_powers[count++] = k;
    if (item_data[cur_item].spell > SPELL_NONE) chosen_powers[count++] = ITEM_POWER_CHARGES;
    num_chosen_powers = count;
    for (k = count; k < MAX_ITEM_POWERS; k++) chosen_powers[k] = NO_ITEM_POWER;
    List_Item_Powers();
    for (listed = 0; listed < column_lengths[0] + column_lengths[1] + column_lengths[2]; listed++)
        for (j = 0; j < MAX_ITEM_POWERS; j++)
            if (listed_powers[listed] == chosen_powers[j]) listed_power_selected[listed] = 1;
    item_cost = Calculate_Item_Cost();
}

/* Lists in listed_powers the item powers the edited item's type allows: the bonuses in
   columns 0 and 1, a -1 gap between groups, the other powers in column 2; returns how many. */
int far List_Item_Powers(void)
{
    int prev_group, last_gap;
    int num_listed, column, power;

    num_listed = 0;
    last_gap = 0;
    column = 0;
    for (power = 0; power < 3; power++) column_lengths[power] = 0;
    for (power = ITEM_POWER_ATTACK; power < ITEM_POWER_SPELLS; power++) {
        if ((item_power_records[power].item_types & item_type_bit) > 0) {
            if (num_listed && item_power_records[power].group != prev_group) {
                listed_powers[num_listed] = POWER_LIST_GAP;
                last_gap = num_listed;
                column_lengths[column] = column_lengths[column] + 1;
                num_listed++;
            }
            prev_group = item_power_records[power].group;
            column_lengths[column] = column_lengths[column] + 1;
            /* a gap that would be the column's 17th entry is dropped */
            if (column_lengths[column] > 17 && listed_powers[num_listed - 1] == POWER_LIST_GAP) {
                num_listed--;
                column_lengths[column] = column_lengths[column] - 1;
            }
            /* a full column: its last group moves on to the next column */
            if (column_lengths[column] > 16) {
                column_lengths[column + 1] = column_lengths[column] - last_gap;
                column_lengths[column] = last_gap;
                column++;
            }
            listed_powers[num_listed] = power;
            num_listed++;
        }
    }
    column = 2;
    for (power = ITEM_POWER_SPELLS; power < NUM_ITEM_POWERS; power++) {
        if ((item_power_records[power].item_types & item_type_bit) > 0) {
            listed_powers[num_listed] = power;
            column_lengths[column] = column_lengths[column] + 1;
            num_listed++;
        }
    }
    return num_listed;
}

/*
 * Draws the item editor's spell list for an embedded spell, over the dimmed editor: up to 26
 * spell names in two columns of 13 from first_spell_entry on, and the Charges box beside the
 * chosen entry, chosen_spell_entry.
 */
void far Draw_Embed_Spell_List(void)
{
    int y, column, row;
    char font_colors[5];
    char spell_name[20];
    register int i, x;

    x = 28;
    y = 12;
    Draw_Item_Editor();
    Reset_Picture_Frame(done_button_picture);
    Draw_Picture(281, 180, done_button_picture);
    Draw_Rectangle_Effect(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, RECTANGLE_DARKEN);
    Draw_Picture(7, 6, item_pictures[item_picture]);
    Draw_Picture(x, y, spell_book_picture);
    Draw_Picture(42, 16, spell_list_prev_picture);
    Draw_Picture(286, 16, spell_list_next_picture);
    font_colors[1] = 0xB1;
    font_colors[2] = 0xB2;
    font_colors[3] = 0xB3;
    font_colors[4] = 0xB3;
    Set_Text_Shadow_Color(0x13);
    Set_Font_Colors(4, font_colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM);
    Set_Text_Background_Color(0x13);
    Draw_String_Centered(160, 2, "Choose a spell to embed in this item");
    for (i = 1; i < 5; i++)
        font_colors[i] = 0x27;
    Set_Text_Shadow_Color(0xC0);
    Set_Font_Colors(3, font_colors);
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM);
    for (i = first_spell_entry; i < first_spell_entry + EDITOR_SPELL_LIST_ROWS * 2 && i < num_embeddable_spells; i++) {
        Far_String_Copy(spell_name, 0, spelldat_records[embeddable_spells[i]].name);
        Draw_String(x + (i - first_spell_entry) / EDITOR_SPELL_LIST_ROWS * 140 + 20,
            y + i % EDITOR_SPELL_LIST_ROWS * 10 + 17, spell_name);
    }
    /* the Charges box goes in the other column, level with the chosen spell (row 1 for row 0,
       as Choose_Spell_To_Embed puts its buttons) */
    if (chosen_spell_entry >= 0) {
        if (chosen_spell_entry > EDITOR_SPELL_LIST_ROWS - 1) {
            row = chosen_spell_entry - EDITOR_SPELL_LIST_ROWS;
            column = 1;
        } else {
            row = chosen_spell_entry;
            column = 0;
        }
        if (chosen_spell_entry == 0)
            row = 1;
        Draw_Picture(x + 155 - column * 140, y + row * 10 - 4, charges_picture);
        Draw_String_Centered(x + 204 - column * 140, y + row * 10 + 1, "Charges");
    }
}

/*
 * Runs the spell list for embedding a spell in the edited item: pages through the spells 26 at a
 * time, sets the item's spell and then, from the four Charges buttons, its charges (1-4). Returns
 * the spell, a SPELLDAT.LBX index, or 0 if cancelled.
 */
unsigned char far Choose_Spell_To_Embed(void)
{
    int spell, input, done, cancel_field, j, x, y, prev_page_field, next_page_field;
    int spell_fields[EDITOR_SPELL_LIST_ROWS * 2];   /* by entry on the page; then the four Charges buttons */
    int entry;

    x = 28;
    y = 12;
    Load_Picture_Base_Palette(spell_book_picture);
    Build_Shade_Remap_Table();
    chosen_spell_entry = -1;
    Clear_Controls();
    Set_Redraw_Routine(Draw_Embed_Spell_List, 2);
    cancel_field = Add_Click_Area(187, 168, 205, 199, (char *)-1, -1);
    prev_page_field = Add_Click_Area(42, 16, 57, 31, (char *)-1, -1);
    next_page_field = Add_Click_Area(286, 16, 301, 31, (char *)-1, -1);
    for (entry = 0; entry < EDITOR_SPELL_LIST_ROWS * 2; entry++) spell_fields[entry] = NO_CONTROL;
    Set_Font_Style_Shadow_Down(3, COLOR_SET_CUSTOM);
    /* BUG: after a page turn, a blank row of a page shorter than the first can be clicked, which
       asks for charges and then embeds nothing, and rows the first page lacked cannot be clicked.
       The click areas are laid out once, for the page first_spell_entry shows as the list opens
       (the one last left), and not again when the page turns; a blank row reads embeddable_spells
       past num_embeddable_spells, which List_Embeddable_Spells never writes and so holds 0,
       SPELL_NONE, which Run_Item_Editor takes as cancelled. */
    for (entry = 0; entry + first_spell_entry < num_embeddable_spells && entry < EDITOR_SPELL_LIST_ROWS * 2; entry++)
        spell_fields[entry] = Add_Click_Area(x + entry / EDITOR_SPELL_LIST_ROWS * 140 + 18,
            y + entry % EDITOR_SPELL_LIST_ROWS * 10 + 17,
            x + entry / EDITOR_SPELL_LIST_ROWS * 140 + 123, y + entry % EDITOR_SPELL_LIST_ROWS * 10 + 26, "", -1);
    done = 0;
    while (done == 0) {
        input = Get_Input();
        if (input == prev_page_field && first_spell_entry > 0) first_spell_entry -= EDITOR_SPELL_LIST_ROWS * 2;
        /* LATENT BUG: were 27 to 33 spells left from the page shown, the next page arrow would do
           nothing, so the last 1 to 7 could not be reached. A page holds 26, but the page turns only
           while num_embeddable_spells - first_spell_entry is more than 33. The list has 87 entries
           (78 spells and the 9 strays of List_Embeddable_Spells), leaving 87, 61, 35 and 9 from its
           pages; only were the bytes it reads as the eligibility of spells 212 and 213, which nothing
           writes, both 1-127 would it have 85, and then only strays would be out of reach. */
        if (input == next_page_field && num_embeddable_spells - first_spell_entry > 33)
            first_spell_entry += EDITOR_SPELL_LIST_ROWS * 2;
        if (input == cancel_field) {
            spell = SPELL_NONE;
            done = 1;
        }
        for (entry = 0; entry < EDITOR_SPELL_LIST_ROWS * 2; entry++) {
            if (spell_fields[entry] == input) {
                spell = embeddable_spells[entry];   /* overwritten at once */
                chosen_spell_entry = entry;
                item_data[cur_item].spell = embeddable_spells[entry + first_spell_entry];
                spell = embeddable_spells[entry + first_spell_entry];
                item_data[cur_item].charges = 0;
                Clear_Controls();
                /* done serves here as the spell's column, 1 the right one, and entry as its row:
                   the Charges buttons go in the other column, level with it, row 1 for row 0 */
                if (entry > EDITOR_SPELL_LIST_ROWS - 1) done = 1; else done = 0;
                if (entry == 0) entry = 1;
                for (j = 0; j < MAX_ITEM_CHARGES; j++)
                    spell_fields[j] = Add_Button(x + j * 23 + 158 - done * 140,
                        y + entry % EDITOR_SPELL_LIST_ROWS * 10 + 11,
                        "", charges_button_pictures[j], "", -1);
                while (item_data[cur_item].charges == 0) {
                    input = Get_Input();
                    for (j = 0; j < MAX_ITEM_CHARGES; j++)
                        if (spell_fields[j] == input) item_data[cur_item].charges = j + 1;
                    if (item_data[cur_item].charges == 0) {
                        Set_Draw_To_Back_Page();
                        Draw_Embed_Spell_List();
                        Show_Back_Page();
                    }
                }
                done = 1;
                break;
            }
        }
        if (done == 0) {
            Set_Draw_To_Back_Page();
            Draw_Embed_Spell_List();
            Show_Back_Page();
        }
    }
    return spell;
}

/* Gives out premade item premade_item, as the game does: marks it used, loads its ITEMDATA.LBX
   record into item_data[MAX_ITEMS] and adds a copy of it with Add_Item. Here item_data holds the
   edited items, so this would overwrite Item #133. */
void far Unused_Add_Premade_Item(int premade_item)
{
    struct Item_Data record;

    premade_items_used[premade_item] = 1;
    Load_LBX_Records_To_Buffer("Itemdata.LBX", 0, &record, premade_item, 1, sizeof(struct Item_Data));
    Far_Copy(&item_data[MAX_ITEMS], (void far *)&record, sizeof(struct Item_Data));
    Add_Item(MAX_ITEMS);
    return;
}

/* Copies item item_idx into the first unused item_data record of the first MAX_ITEMS + 1 (MAX_ITEMS, the
   last, being the record Unused_Add_Premade_Item fills); returns the new item's index, or -1 if none is free. */
int far Add_Item(int item_idx)
{
    int i, new_item = -1;

    for (i = 0; i < MAX_ITEMS + 1; i++) {
        if (item_data[i].cost <= 0) {
            Far_Copy(&item_data[i], &item_data[item_idx], sizeof(struct Item_Data));
            new_item = i;
            break;
        }
    }
    return new_item;
}

/* Chooses at random a premade ITEMDATA.LBX item not yet given out whose required spell books
   are within spell_books (by realm) and whose cost is within max_cost (0: any); returns its
   index. It tries until it finds one; mode, which WIZARDS.EXE's Create_Random_Item reads, goes
   unused here. */
int far Unused_Choose_Premade_Item(int unused_mode, int *spell_books, int max_cost)
{
    int cost_limit;
    struct Item_Data record;
    register int premade_item = -1;
    int realm;

    if (max_cost == 0) cost_limit = 20000;
    else cost_limit = max_cost;
    /* LATENT BUG: with no premade item left that fits, the item maker would hang. The loop rolls
       until one fits, without the 50-try limit of the game's Create_Random_Item; nothing calls it. */
    while (premade_item == -1) {
        premade_item = Roll_Die(NUM_PREMADE_ITEMS) - 1;
        Load_LBX_Records_To_Buffer("Itemdata.LBX", 0, &record, premade_item, 1, sizeof(struct Item_Data));
        if (premade_items_used[premade_item] == 1) premade_item = -1;
        for (realm = 0; realm < REALM_ARCANE; realm++)
            if (record.required_spell_books[realm] > spell_books[realm]) premade_item = -1;
        if (record.cost > cost_limit) premade_item = -1;
    }
    return premade_item;
}

/* Deletes an item: a cost of 0 marks its item_data record unused. */
void far Unused_Delete_Item(int item_idx)
{
    item_data[item_idx].cost = 0;
}

/* Plays the button click sound (SOUNDFX.LBX entry 2); unlike WIZARDS.EXE's Play_Click_Sound it
   does not check the Sound Effects setting. */
void far Unused_Play_Button_Click_Sound(void)
{
    Play_Music_Or_Sound(button_click_sound);
}

/* Plays the warning sound (SOUNDFX.LBX entry 0); unlike WIZARDS.EXE's Play_Warning_Sound it does not
   check the Sound Effects setting. */
void far Play_Warning_Sound(void)
{
    Play_Music_Or_Sound(warning_sound);
}

/* Plays the button click sound, the same as Unused_Play_Button_Click_Sound (as WIZARDS.EXE has Play_Click_Sound_2
   beside Play_Click_Sound); nothing in ITEMMAKE.EXE calls either. */
void far Unused_Play_Button_Click_Sound_2(void)
{
    Play_Music_Or_Sound(button_click_sound);
}

/* Shows the back page with the transition screen_transition asks for, resets it,
   and prints the frame's ticks if show_frame_time. */
void far Show_Back_Page(void)
{
    switch (screen_transition) {
    case TRANSITION_NONE: Apply_Palette(); Draw_Controls_And_Flip(); break;
    case TRANSITION_WIPE: Left_To_Right_Wipe_To_Back_Page(); break;
    case TRANSITION_FADE_IN: Draw_Controls_And_Flip(); Fade_In_4_Steps(); break;
    case TRANSITION_DISSOLVE: Apply_Palette(); Dissolve_To_Back_Page(); break;
    case TRANSITION_ZOOM:
        Zoom_To_Back_Page(transition_zoom_x, transition_zoom_y,
            transition_zoom_steps, screen_space); break;
    }
    screen_transition = TRANSITION_NONE;
    if (show_frame_time) Draw_Debug_Labeled_Number(26, 0, Ticks_Since_Mark(), "Time:");
}

/* Fades the whole screen to black in four steps of 25%, one tick each. */
void far Fade_Out_4_Steps(void)
{
    int fade_percent;

    for (fade_percent = 25; fade_percent < 101; fade_percent += 25) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Fades the whole screen in from black in four steps (75%, 50%, 25%, 0% faded), one tick each;
   it starts at 75%, as if the screen were already black. */
void far Fade_In_4_Steps(void)
{
    int fade_percent;

    for (fade_percent = 75; fade_percent >= 0; fade_percent -= 25) {
        Mark_Time();
        Flag_Palette_Range(0, 0xFF);
        Apply_Faded_Palette(fade_percent);
        Wait_Ticks_After_Mark(1);
    }
}

/* Loads the item editor's sound effects: the warning sound (SOUNDFX.LBX entry 0) and the button
   click sound (entry 2). */
void far Load_Item_Editor_Sounds(void)
{
    warning_sound = Load_LBX_Entry("SOUNDFX.LBX", SOUND_WARNING);
    button_click_sound = Load_LBX_Entry("SOUNDFX.LBX", SOUND_BUTTON_CLICK);
}

/* Advances the item picture's glow, itemmake_item_glow_step, one frame every second call. */
void far Step_Item_Glow(void)
{
    itemmake_item_glow_delay = (itemmake_item_glow_delay + 1) % 2;
    if (itemmake_item_glow_delay < 1)
        itemmake_item_glow_step = (itemmake_item_glow_step + 1) % 8;
}

/*
 * Draws the item editor's item picture, item_pictures[shown_item.picture], into the 19x19
 * bitmap and, if the item has an item power (shown_item.powers), outlines it in the glow of the
 * realm of the first power found (realm_glow_colors, frame itemmake_item_glow_step).
 */
void far Draw_Glowing_Item_Picture(unsigned bitmap)
{
    unsigned long powers;
    int realm;   /* a GLOW_ constant */

    Draw_Picture_To_Bitmap(item_pictures[shown_item.picture], work_picture_buf);
    Create_Blank_Bitmap(19, 19, bitmap);
    Draw_Bitmap_To_Bitmap(2, 2, bitmap, work_picture_buf);
    powers = shown_item.powers;
    realm = GLOW_NONE;
    if (powers != 0) {
        if (powers & POWER_HASTE) realm = GLOW_SORCERY;
        else if (powers & POWER_PHANTASMAL) realm = GLOW_SORCERY;
        else if (powers & POWER_CHAOS) realm = GLOW_CHAOS;
        else if (powers & POWER_TRUE_SIGHT) realm = GLOW_LIFE;
        else if (powers & POWER_LIONHEART) realm = GLOW_LIFE;
        else if (powers & POWER_REGENERATION) realm = GLOW_NATURE;
        else if (powers & POWER_INVISIBILITY) realm = GLOW_SORCERY;
        else if (powers & POWER_WRAITH_FORM) realm = GLOW_DEATH;
        else if (powers & POWER_PLANAR_TRAVEL) realm = GLOW_LIFE;
        else if (powers & POWER_INVULNERABILITY) realm = GLOW_LIFE;
        else if (powers & POWER_VAMPIRIC) realm = GLOW_CHAOS;
        else if (powers & POWER_LIGHTNING) realm = GLOW_CHAOS;
        else if (powers & POWER_DESTRUCTION) realm = GLOW_CHAOS;
        else if (powers & POWER_POWER_DRAIN) realm = GLOW_DEATH;
        else if (powers & POWER_ELEMENTAL_ARMOR) realm = GLOW_NATURE;
        else if (powers & POWER_MAGIC_IMMUNITY) realm = GLOW_SORCERY;
        else if (powers & POWER_RIGHTEOUSNESS) realm = GLOW_LIFE;
        else if (powers & POWER_MERGING) realm = GLOW_NATURE;
        else if (powers & POWER_FLIGHT) realm = GLOW_SORCERY;
        else if (powers & POWER_PATH_FINDING) realm = GLOW_NATURE;
        else if (powers & POWER_GIANT_STRENGTH) realm = GLOW_NATURE;
        else if (powers & POWER_HOLY_AVENGER) realm = GLOW_LIFE;
        else if (powers & POWER_DEATH) realm = GLOW_DEATH;
        else if (powers & POWER_FLAMING) realm = GLOW_CHAOS;
        else if (powers & POWER_GUARDIAN_WIND) realm = GLOW_SORCERY;
        else if (powers & POWER_RESIST_ELEMENTS) realm = GLOW_NATURE;
        else if (powers & POWER_STONING) realm = GLOW_NATURE;
        else if (powers & POWER_RESIST_MAGIC) realm = GLOW_SORCERY;
        else if (powers & POWER_CLOAK_OF_FEAR) realm = GLOW_DEATH;
        else if (powers & POWER_BLESS) realm = GLOW_LIFE;
        else if (powers & POWER_ENDURANCE) realm = GLOW_LIFE;
        else if (powers & POWER_WATER_WALKING) realm = GLOW_NATURE;
    }
    if (realm != GLOW_NONE) {
        Outline_Bitmap(bitmap, 255);
        Replace_Bitmap_Color_Scattered(bitmap, 0xFF, realm_glow_colors[realm][itemmake_item_glow_step]);
    }
}

/* Does nothing; nothing in ITEMMAKE.EXE calls it. */
void far Unused_Item_Stub_1(void)
{
}

/* Does nothing; nothing in ITEMMAKE.EXE calls it. */
void far Unused_Item_Stub_2(void)
{
}

/* Reads one input and throws it away; nothing in ITEMMAKE.EXE calls it. */
void far Unused_Discard_Input(void)
{
    Get_Input();
    return;
}

/* Loads the game settings and save slots from MAGIC.SET, or, if there is none, sets them to their
   defaults and writes a new MAGIC.SET. Unlike WIZARDS.EXE, it does not check the file's size. */
void far Load_Game_Settings(void)
{
    char found_name[30];
    int settings_file;

    /* MAGIC.SET holds settings. */
    if (!Find_File("MAGIC.SET", found_name)) {
        Default_Game_Settings();
        settings_file = fopen("MAGIC.SET", "wb");
        fwrite(&settings, sizeof(settings), 1, settings_file);
    } else {
        settings_file = fopen("MAGIC.SET", "rb");
        fread(&settings, sizeof(settings), 1, settings_file);
    }
    fclose(settings_file);
}

/* Sets MAGIC.SET's settings to their defaults (options off; Intro, 4 opponents, medium land,
   normal magic) and marks every save slot empty. */
void far Default_Game_Settings(void)
{
    int slot;

    settings.sound_effects = 0;
    settings.background_music = 0;
    settings.event_music = 0;
    settings.enemy_moves = 0;
    settings.enemy_spells = 0;
    settings.random_events_enabled = 0;
    settings.end_of_turn_wait = 0;
    settings.end_of_turn_summary = 0;
    settings.spell_book_ordering = 0;
    settings.strategic_combat_only = 0;
    settings.spell_animations = 0;
    settings.unused_city_spell_events = 0;
    settings.unused_overland_spell_events = 0;
    settings.unused_summoning_events = 0;
    settings.auto_unit_information = 0;
    settings.show_node_owners = 0;
    settings.expanding_help = 0;
    settings.setup_difficulty = DIFFICULTY_INTRO;
    settings.setup_opponents = 4;
    settings.setup_magic = MAGIC_NORMAL;
    settings.setup_land_size = LAND_MEDIUM;
    settings.input_mode = INPUT_MOUSE;
    settings.sound_mode = PLAY_MUSIC_AND_SOUNDS;
    for (slot = 0; slot < NUM_SAVE_SLOTS; slot++)
        settings.save_slot_used[slot] = 0;
}

/* Empty: in WIZARDS.EXE and MAGIC.EXE called by Zoom_Window_To (Expanding Help's zoom of a window)
   instead of zooming when Expanding Help is off; not called here. */
void far Empty_Expanding_Help_Off_Hook(void)
{
}

/* Empty: in WIZARDS.EXE and MAGIC.EXE called by Zoom_Window_To (Expanding Help's zoom of a window)
   just before its five steps; not called here. */
void far Empty_Window_Zoom_Start_Hook(void)
{
}
