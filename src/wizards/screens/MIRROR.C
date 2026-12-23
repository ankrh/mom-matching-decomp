#include "GLOBALS.H"
int mirror_wizard;
int *mirror_book_pictures;    /* pictures, one per spell book, by realm */
int mirror_top;     /* screen pixels */
int mirror_left;     /* screen pixels */
int mirror_num_books;
/* 0-10 relations, Hate to Harmony, by (relations + 100) / 20; 11-15 by treaty + 11 */
char *relation_treaty_names[16] ={"Hate", "Troubled", "Tense", "Restless", "Unease", "Neutral", "Relaxed", "Calm", "Peaceful", "Friendly", "Harmony", "No Treaty", "Wizard Pact", "Alliance", "War", "Final War"};

/*
 * Shows wizard's Mirror page until the player clicks anywhere or presses Esc; another wizard's
 * page zooms out of the screen box x1,y1-x2,y2 (their portrait on the calling screen).
 */
void far Run_Mirror_Screen(int wizard, int x1, int y1, int x2, int y2)
{
    int key;
    int done_key;
    register int done;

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
    mirror_left = 0x4B;
    mirror_top = 2;
    if (mirror_wizard != human_player) {
        Set_Draw_To_Back_Page();
        Draw_Mirror_Page();
        Zoom_Window(mirror_left, mirror_top, mirror_left + 0xB3, mirror_top + 0xC3, x1, y1, x2, y2, 1);
    }
    Set_Input_Delay(1);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        done_key = Add_Click_Area(0, 0, 0x13F, 0xC7, "\x1b", -1);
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
    screen_transition = 3;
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
    int unused;             /* set, never read */
    int books_left;
    int hero_unit;
    signed char *retorts;   /* the wizard's 18 retort flags, Alchemy first */
    int fame;
    char font_colors[6];
    int relation;
    int y;
    int width;
    int retorts_left;
    char space[4];
    signed char retort_list[18];   /* the retorts the wizard has */
    int retort_helps[18];          /* HELP entry of each retort */
    register int count;
    register int x;

    strcpy(space, " ");
    retort_helps[0] = 0x2B5;
    retort_helps[1] = 0x2B6;
    retort_helps[2] = 0x2C1;
    retort_helps[3] = 0x2C2;
    retort_helps[4] = 0x2C3;
    retort_helps[5] = 0x2C4;
    retort_helps[6] = 0x2BD;
    retort_helps[7] = 0x2BB;
    retort_helps[8] = 0x2B7;
    retort_helps[9] = 0x2BC;
    retort_helps[10] = 0x2B8;
    retort_helps[11] = 0x2C5;
    retort_helps[12] = 0x2C6;
    retort_helps[13] = 0x2BE;
    retort_helps[14] = 0x2BF;
    retort_helps[15] = 0x2BA;
    retort_helps[16] = 0x2C0;
    retort_helps[17] = 0x2B9;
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
    Set_Font_Style_Shadow_Down(4, 15, 0, 0);
    Draw_String_Centered(mirror_left + 0x72, mirror_top + 11, wizard_records[mirror_wizard].name);
    help_regions[14].help_entry = -1;
    help_regions[15].help_entry = -1;
    help_regions[16].help_entry = -1;
    help_regions[17].help_entry = -1;
    if (mirror_wizard != human_player) {
        relation = (wizard_records[mirror_wizard].relations[human_player] + 100) / 20;
        Set_Font_Style_Shadow_Down(1, 15, 0, 0);
        strcpy(text_buf, "Relations:");
        strcat(text_buf, space);
        strcat(text_buf, relation_treaty_names[relation]);
        Draw_String(mirror_left + 0x3B, mirror_top + 0x19, text_buf);
        help_regions[14].help_entry = 0x10F;
        help_regions[14].x1 = mirror_left + 0x3B;
        help_regions[14].y1 = mirror_top + 0x19;
        help_regions[14].x2 = mirror_left + 0x9F;
        help_regions[14].y2 = mirror_top + 0x20;
        strcpy(text_buf, "Treaties:");
        strcat(text_buf, space);
        strcat(text_buf, relation_treaty_names[wizard_records[mirror_wizard].treaty[human_player] + 11]);
        Draw_String(mirror_left + 0x3B, mirror_top + 0x21, text_buf);
        help_regions[15].help_entry = -1;
        if (wizard_records[mirror_wizard].treaty[human_player] == 1)
            help_regions[15].help_entry = 0x319;
        if (wizard_records[mirror_wizard].treaty[human_player] == 2)
            help_regions[15].help_entry = 0x31A;
        help_regions[15].x1 = mirror_left + 0x3B;
        help_regions[15].y1 = mirror_top + 0x21;
        help_regions[15].x2 = mirror_left + 0x9F;
        help_regions[15].y2 = mirror_top + 0x28;
        strcpy(text_buf, "Personality:");
        strcat(text_buf, space);
        /* the personality names' pointers are the data's entries 24-29 of enchantment_upkeep */
        strcat(text_buf, (char *)enchantment_upkeep[wizard_records[mirror_wizard].personality + 24]);
        Draw_String(mirror_left + 0x3B, mirror_top + 0x29, text_buf);
        help_regions[16].help_entry = wizard_records[mirror_wizard].personality + 0x30E;
        help_regions[16].x1 = mirror_left + 0x3B;
        help_regions[16].y1 = mirror_top + 0x29;
        help_regions[16].x2 = mirror_left + 0x9F;
        help_regions[16].y2 = mirror_top + 0x30;
        strcpy(text_buf, "Objective:");
        strcat(text_buf, space);
        /* the objective names' pointers are the data's entries 6-10 of personality_relation_bonus */
        strcat(text_buf, (char *)personality_relation_bonus[wizard_records[mirror_wizard].objective + 6]);
        Draw_String(mirror_left + 0x3B, mirror_top + 0x31, text_buf);
        help_regions[17].help_entry = wizard_records[mirror_wizard].objective + 0x314;
        help_regions[17].x1 = mirror_left + 0x3B;
        help_regions[17].y1 = mirror_top + 0x31;
        help_regions[17].x2 = mirror_left + 0x9F;
        help_regions[17].y2 = mirror_top + 0x38;
    }
    Set_Font_Style_Shadow_Down(1, 15, 0, 0);
    Draw_Number_Right(mirror_left + 0x1F, mirror_top + 0x4B, wizard_records[mirror_wizard].gold);
    Draw_Number_Right(mirror_left + 0x9F, mirror_top + 0x4B, wizard_records[mirror_wizard].mana);
    Set_Font_Style_Shadow_Down(0, 15, 0, 0);
    Draw_String(mirror_left + 0x22, mirror_top + 0x4B, "GP");
    Draw_String(mirror_left + 0xA2, mirror_top + 0x4B, "MP");
    /* the spell books, 8 pixels apart, centred on the page */
    i = mirror_num_books * 8 / 2;
    books_left = mirror_left + (90 - i);
    for (i = 0; i < mirror_num_books; i++)
        Draw_Picture(books_left + i * 8, mirror_top + 0x42, mirror_book_pictures[i]);
    help_regions[7].help_entry = -1;
    fame = Wizard_Fame(mirror_wizard);
    if (fame > 0) {
        help_regions[7].help_entry = 0x2FD;
        Set_Font_Style_Shadow_Down(2, 15, 0, 0);
        Draw_Number_Right(mirror_left + 0x4F, mirror_top + 0x60, fame);
        Draw_String(mirror_left + 0x55, mirror_top + 0x60, "Fame");
    }
    help_regions[8].help_entry = -1;
    help_regions[9].help_entry = -1;
    help_regions[10].help_entry = -1;
    help_regions[11].help_entry = -1;
    help_regions[12].help_entry = -1;
    help_regions[13].help_entry = -1;
    strcpy(text_buf, "");
    count = 0;
    retorts = &wizard_records[mirror_wizard].alchemy;
    for (i = 0; i < 18; i++) {
        if (retorts[i] == 1)
            retort_list[count++] = i;
    }
    if (count > 0) {
        /* "A, B and C.", wrapped to the page's width */
        Set_Text_Shadow_Color(0xEA);
        Set_Font_Style_Shadow_Down(1, 15, 0, 0);
        Set_Font_Space_Width(1);
        strcpy(text_buf, "");
        retorts_left = mirror_left + 13;
        x = retorts_left;
        y = mirror_top + 0x6F;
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
            if (x + width > retorts_left + 0x9B) {
                x = retorts_left;
                y += 7;
            }
            Draw_String(x, y, text_buf);
            /* BUG: on a computer wizard's Mirror page, the Relations, Treaties, Personality and
             * Objective lines lose their help to a 7th to 10th retort, and an 11th or later has
             * no help. Help areas 8-13 hold six retorts, as many as the player can pick or find
             * in lairs, but Create_Computer_Wizards gives a computer wizard retorts up to its 11
             * to 15 picks; help_regions[i + 8] of the 7th to 10th is areas 14-17, and of the 11th
             * on lies past the 18 that Set_Mirror_Help sets. */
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
    Set_Font_Style_Shadow_Down(2, 15, 0, 0);
    Draw_String(mirror_left + 0x4A, mirror_top + 0x83, "Heroes");
    Set_Font_Style_Shadow_Down(1, 15, 0, 0);
    count = 0;
    for (i = 0; i < 6; i++) {
        hero_unit = wizard_records[mirror_wizard].heroes[i].unit_idx;
        if (hero_unit > -1 && unit_list[hero_unit].owner != -1) {
            strcpy(text_buf, wizard_records[mirror_wizard].heroes[i].name);
            strcat(text_buf, space);
            strcat(text_buf, "The");
            strcat(text_buf, space);
            strcat(text_buf, unit_types[unit_list[hero_unit].unit_type].name);
            Draw_String(mirror_left + 13, mirror_top + count * 8 + 0x8E, text_buf);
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
    register int realm;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(20);
    mirror_book_pictures = Near_Allocate_Next(40);
    /* LILWIZ holds each portrait in the 5 banner colours */
    wizard_portrait_pictures[0] = Load_LBX_Entry_Into_Space("LILWIZ", wizard_records[mirror_wizard].portrait * 5 + wizard_records[mirror_wizard].banner, screen_space);
    for (i = 0; i < 18; i++)
        spell_book_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 0x21, screen_space);
    for (i = 0; i < 15; i++)
        treaty_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 0x3C, screen_space);
    mirror_num_books = 0;
    for (realm = 0; realm < 5; realm++) {
        realm_pictures = realm * 3;
        variant = 0;
        for (i = 0; i < wizard_records[mirror_wizard].spell_books[realm]; i++) {
            mirror_book_pictures[mirror_num_books] = spell_book_pictures[realm_pictures + variant];
            variant = (variant + 1) % 3;
            mirror_num_books++;
        }
    }
}

