/*
 * The Mirror: a page on a wizard, with its fame, spell books, retorts and treaties.
 */
#include "GLOBALS.H"
int mirror_wizard;
int *mirror_book_pictures;    /* pictures, one per spell book, by realm */
int mirror_top;     /* screen pixels */
int mirror_left;     /* screen pixels */
int mirror_num_books;
/* 0-10 relations, Hate to Harmony, by (relations + 100) / 20; from NUM_RELATION_LEVELS on by treaty */
char *relation_treaty_names[16] ={"Hate", "Troubled", "Tense", "Restless", "Unease", "Neutral", "Relaxed",
    "Calm", "Peaceful", "Friendly", "Harmony", "No Treaty", "Wizard Pact", "Alliance", "War", "Final War"};

/*
 * Shows wizard's Mirror page until the player clicks anywhere or presses Esc; another wizard's
 * page zooms out of the screen box x1,y1-x2,y2 (their portrait on the calling screen).
 */
void far Run_Mirror_Screen(int wizard, int x1, int y1, int x2, int y2)
{
    int key;
    int done_key;
    int done;

    mirror_wizard = wizard;
    Clear_Controls();
    Set_Draw_To_Back_Page();
    Copy_Shown_Page_To_Back_Page();
    Save_Back_Page_To_Page_2();
    Show_Back_Page();
    Load_Mirror_Pictures();
    Clear_Help_Regions();
    Compute_Wizards_Power();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(Draw_Mirror_Page, 1);
    Set_Mirror_Help();
    mirror_left = 75;
    mirror_top = 2;
    if (mirror_wizard != human_player) {
        Set_Draw_To_Back_Page();
        Draw_Mirror_Page();
        Zoom_Window(mirror_left, mirror_top, mirror_left + 179, mirror_top + 195, x1, y1, x2, y2, 1);
    }
    Set_Input_Delay(1);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        done_key = Add_Click_Area(0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, HOTKEY_ESC, -1);
        key = Get_Input();
        if (key == done_key) {
            Play_Click_Sound();
            done = -1;
        }
        if (!done) {
            Restore_Back_Page_From_Page_2();
            Draw_Mirror_Page();
            Show_Back_Page();
            Wait_Ticks_After_Mark(1);
        }
    }
    Clear_Help_Regions();
    Clear_Controls();
    Disable_Redraw_Routine();
    screen_transition = TRANSITION_DISSOLVE;
}

/*
 * Draws mirror_wizard's Mirror page (name; for another wizard their relations, treaty, personality
 * and objective; gold, mana, spell books, fame, retorts and heroes) and points the page's help
 * areas at each line.
 * Changed in CP 1.60 (W047FEAT): the wizard's gold and mana are drawn 14 pixels higher, above the
 * spell books.
 */
void far Draw_Mirror_Page(void)
{
    int i;
    int unused;
    int books_left;
    int hero_unit;
    signed char *retorts;   /* the wizard's retort flags, Alchemy first */
    int fame;
    char font_colors[6];
    int relation;
    int y;
    int width;
    int retorts_left;
    char space[4];
    signed char retort_list[NUM_RETORTS];   /* the retorts the wizard has */
    int retort_helps[NUM_RETORTS];  /* HELP entry of each retort */
    register int count;
    register int x;

    strcpy(space, " ");
    retort_helps[RETORT_ALCHEMY] = HELP_ON_ALCHEMY;
    retort_helps[RETORT_WARLORD] = HELP_ON_WARLORD;
    retort_helps[RETORT_CHAOS_MASTERY] = HELP_ON_CHAOS_MASTERY;
    retort_helps[RETORT_NATURE_MASTERY] = HELP_ON_NATURE_MASTERY;
    retort_helps[RETORT_SORCERY_MASTERY] = HELP_ON_SORCERY_MASTERY;
    retort_helps[RETORT_INFERNAL_POWER] = HELP_ON_INFERNAL_POWER;
    retort_helps[RETORT_DIVINE_POWER] = HELP_ON_DIVINE_POWER;
    retort_helps[RETORT_SAGE_MASTER] = HELP_ON_SAGE_MASTER;
    retort_helps[RETORT_CHANNELER] = HELP_ON_CHANNELER;
    retort_helps[RETORT_MYRRAN] = HELP_ON_MYRRAN;
    retort_helps[RETORT_ARCHMAGE] = HELP_ON_ARCHMAGE;
    retort_helps[RETORT_MANA_FOCUSING] = HELP_ON_MANA_FOCUSING;
    retort_helps[RETORT_NODE_MASTERY] = HELP_ON_NODE_MASTERY;
    retort_helps[RETORT_FAMOUS] = HELP_ON_FAMOUS;
    retort_helps[RETORT_RUNEMASTER] = HELP_ON_RUNEMASTER;
    retort_helps[RETORT_CONJURER] = HELP_ON_CONJURER;
    retort_helps[RETORT_CHARISMATIC] = HELP_ON_CHARISMATIC;
    retort_helps[RETORT_ARTIFICER] = HELP_ON_ARTIFICER;
    if (mirror_wizard != human_player)
        Redraw_Zoom_Beam();
    Set_Draw_To_Back_Page();
    Draw_Picture(mirror_left, mirror_top, mirror_background_picture);
    Draw_Picture(mirror_left + 11, mirror_top + 11, wizard_portrait_pictures[0]);
    Set_Text_Shadow_Color(0xEA);
    font_colors[0] = 0x96;
    for (i = 1; i < 6; i++)
        font_colors[i] = i + 0xB1;
    Set_Font_Colors(4, font_colors);
    Set_Font_Style_Shadow_Down(4, COLOR_SET_CUSTOM, 0, 0);
    Draw_String_Centered(mirror_left + 114, mirror_top + 11, wizard_records[mirror_wizard].name);
    /* the help areas: 7 the Fame, 8 to 13 the retorts, 14 to 17 another wizard's relations, treaty, personality and
       objective */
    help_regions[14].help_entry = HELP_NONE;
    help_regions[15].help_entry = HELP_NONE;
    help_regions[16].help_entry = HELP_NONE;
    help_regions[17].help_entry = HELP_NONE;
    if (mirror_wizard != human_player) {
        relation = (wizard_records[mirror_wizard].relations[human_player] + 100) / 20;
        Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
        strcpy(text_buf, "Relations:");
        strcat(text_buf, space);
        strcat(text_buf, relation_treaty_names[relation]);
        Draw_String(mirror_left + 59, mirror_top + 25, text_buf);
        help_regions[14].help_entry = HELP_ON_RELATIONS;
        help_regions[14].x1 = mirror_left + 59;
        help_regions[14].y1 = mirror_top + 25;
        help_regions[14].x2 = mirror_left + 159;
        help_regions[14].y2 = mirror_top + 32;
        strcpy(text_buf, "Treaties:");
        strcat(text_buf, space);
        strcat(text_buf, relation_treaty_names[wizard_records[mirror_wizard].treaty[human_player] +
            NUM_RELATION_LEVELS]);
        Draw_String(mirror_left + 59, mirror_top + 33, text_buf);
        help_regions[15].help_entry = HELP_NONE;
        if (wizard_records[mirror_wizard].treaty[human_player] == TREATY_WIZARD_PACT)
            help_regions[15].help_entry = HELP_ON_WIZARD_PACT;
        if (wizard_records[mirror_wizard].treaty[human_player] == TREATY_ALLIANCE)
            help_regions[15].help_entry = HELP_ON_ALLIANCE;
        help_regions[15].x1 = mirror_left + 59;
        help_regions[15].y1 = mirror_top + 33;
        help_regions[15].x2 = mirror_left + 159;
        help_regions[15].y2 = mirror_top + 40;
        strcpy(text_buf, "Personality:");
        strcat(text_buf, space);
        strcat(text_buf, personality_names[wizard_records[mirror_wizard].personality]);
        Draw_String(mirror_left + 59, mirror_top + 41, text_buf);
        help_regions[16].help_entry = wizard_records[mirror_wizard].personality + HELP_ON_FIRST_PERSONALITY;
        help_regions[16].x1 = mirror_left + 59;
        help_regions[16].y1 = mirror_top + 41;
        help_regions[16].x2 = mirror_left + 159;
        help_regions[16].y2 = mirror_top + 48;
        strcpy(text_buf, "Objective:");
        strcat(text_buf, space);
        strcat(text_buf, objective_names[wizard_records[mirror_wizard].objective]);
        Draw_String(mirror_left + 59, mirror_top + 49, text_buf);
        help_regions[17].help_entry = wizard_records[mirror_wizard].objective + HELP_ON_FIRST_OBJECTIVE;
        help_regions[17].x1 = mirror_left + 59;
        help_regions[17].y1 = mirror_top + 49;
        help_regions[17].x2 = mirror_left + 159;
        help_regions[17].y2 = mirror_top + 56;
    }
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    Draw_Number_Right(mirror_left + 31, mirror_top + 75, wizard_records[mirror_wizard].gold);
    Draw_Number_Right(mirror_left + 159, mirror_top + 75, wizard_records[mirror_wizard].mana);
    Set_Font_Style_Shadow_Down(0, COLOR_SET_CUSTOM, 0, 0);
    Draw_String(mirror_left + 34, mirror_top + 75, "GP");
    Draw_String(mirror_left + 162, mirror_top + 75, "MP");
    /* the spell books, 8 pixels apart, centered on the page */
    i = mirror_num_books * 8 / 2;
    books_left = mirror_left + (90 - i);
    for (i = 0; i < mirror_num_books; i++)
        Draw_Picture(books_left + i * 8, mirror_top + 66, mirror_book_pictures[i]);
    help_regions[7].help_entry = HELP_NONE;
    fame = Wizard_Fame(mirror_wizard);
    if (fame > 0) {
        help_regions[7].help_entry = HELP_ON_FAME;
        Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
        Draw_Number_Right(mirror_left + 79, mirror_top + 96, fame);
        Draw_String(mirror_left + 85, mirror_top + 96, "Fame");
    }
    help_regions[8].help_entry = HELP_NONE;
    help_regions[9].help_entry = HELP_NONE;
    help_regions[10].help_entry = HELP_NONE;
    help_regions[11].help_entry = HELP_NONE;
    help_regions[12].help_entry = HELP_NONE;
    help_regions[13].help_entry = HELP_NONE;
    strcpy(text_buf, "");
    count = 0;
    retorts = &wizard_records[mirror_wizard].alchemy;
    for (i = 0; i < NUM_RETORTS; i++) {
        if (retorts[i] == 1)
            retort_list[count++] = i;
    }
    if (count > 0) {
        /* "A, B and C.", wrapped to the page's width */
        Set_Text_Shadow_Color(0xEA);
        Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
        Set_Font_Space_Width(1);
        strcpy(text_buf, "");
        retorts_left = mirror_left + 13;
        x = retorts_left;
        y = mirror_top + 111;
        if (count > 5)
            y = y - 2;
        unused = 0;
        for (i = 0; i < count; i++) {
            strcpy(text_buf, retort_names[retort_list[i]]);
            if (i + 1 != count) {
                if (i + 2 == count) {
                    strcat(text_buf, space);
                    strcat(text_buf, "and");
                } else
                    strcat(text_buf, ",");
                strcat(text_buf, space);
            }
            width = Get_String_Width(text_buf);
            if (x + width > retorts_left + 155) {
                x = retorts_left;
                y += 7;
            }
            Draw_String(x, y, text_buf);
            /* BUG: on a computer wizard's Mirror page, the Relations, Treaties, Personality and
             * Objective lines lose their help to a 7th to 10th retort, an 11th or later never
             * shows its own help, and a retort on the list's 4th line or below, as a 7th or later
             * often is, shows the Heroes help instead, save on the 4th line's top pixel row. Help
             * areas 8-13 hold six retorts, as many as the player can pick or find in lairs, but
             * Create_Computer_Wizards gives a computer wizard retorts up to its 11 to 15 picks;
             * help_regions[i + 8] of the 7th to 10th is areas 14-17, of the 11th on lies past the
             * 18 that Set_Mirror_Help sets, and the Heroes area 6, searched first, covers the
             * retort lines from the 4th's second pixel row down. */
            help_regions[i + 8].x1 = x;
            help_regions[i + 8].y1 = y;
            help_regions[i + 8].x2 = x + width;
            help_regions[i + 8].y2 = y + 5;
            help_regions[i + 8].help_entry = retort_helps[retort_list[i]];
            x = x + width + 1;
            strcpy(text_buf, "");
        }
        Draw_String(x, y, ".");
    }
    Set_Font_Style_Shadow_Down(2, COLOR_SET_CUSTOM, 0, 0);
    Draw_String(mirror_left + 74, mirror_top + 131, "Heroes");
    Set_Font_Style_Shadow_Down(1, COLOR_SET_CUSTOM, 0, 0);
    count = 0;
    for (i = 0; i < MAX_HIRED_HEROES; i++) {
        hero_unit = wizard_records[mirror_wizard].heroes[i].unit_idx;
        if (hero_unit > -1 && unit_list[hero_unit].owner != PLAYER_NONE) {
            strcpy(text_buf, wizard_records[mirror_wizard].heroes[i].name);
            strcat(text_buf, space);
            strcat(text_buf, "The");
            strcat(text_buf, space);
            strcat(text_buf, unit_types[unit_list[hero_unit].unit_type].name);
            Draw_String(mirror_left + 13, mirror_top + count * 8 + 142, text_buf);
            count++;
        }
    }
}

/*
 * Loads the Mirror page's pictures (mirror_wizard's small portrait in their banner, the spell books
 * and treaty icons) and lines up one spell book picture per book the wizard has, realm by realm.
 */
void far Load_Mirror_Pictures(void)
{
    int variant;            /* each realm has 3 book pictures, used in turn */
    int realm_pictures;     /* the realm's first book picture */
    register int i;
    int realm;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(20);
    mirror_book_pictures = Near_Allocate_Next(40);
    /* LILWIZ holds each portrait in the 5 banner colors */
    wizard_portrait_pictures[0] = Load_LBX_Entry_Into_Space("LILWIZ",
        wizard_records[mirror_wizard].portrait * 5 + wizard_records[mirror_wizard].banner, screen_space);
    for (i = 0; i < 18; i++)
        spell_book_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 33, screen_space);
    for (i = 0; i < 15; i++)
        treaty_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 60, screen_space);
    mirror_num_books = 0;
    for (realm = 0; realm < REALM_ARCANE; realm++) {
        realm_pictures = realm * 3;
        variant = 0;
        for (i = 0; i < wizard_records[mirror_wizard].spell_books[realm]; i++) {
            mirror_book_pictures[mirror_num_books] = spell_book_pictures[realm_pictures + variant];
            variant = (variant + 1) % 3;
            mirror_num_books++;
        }
    }
}
