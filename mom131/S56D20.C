#include "MOM.H"
int mirror_wizard;
int *mirror_book_pictures;    /* pictures, one per spell book, by realm */
int mirror_top;     /* screen pixels */
int mirror_left;     /* screen pixels */
int mirror_num_books;
/* 0-10 relations, Hate to Harmony, by (relations + 100) / 20; 11-15 by treaty + 11 */
char *relation_treaty_names[16] ={"Hate", "Troubled", "Tense", "Restless", "Unease", "Neutral", "Relaxed", "Calm", "Peaceful", "Friendly", "Harmony", "No Treaty", "Wizard Pact", "Alliance", "War", "Final War"};

/*
 * Opens wizard a's mirror page (zooming it out of x1,y1-x2,y2 for another wizard) and redraws it
 * each frame until its click area is hit.
 */
void far FUN_56D20(int wizard, int x1, int y1, int x2, int y2)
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
    FUN_576CB();
    Clear_Help_Regions();
    Compute_Wizards_Power();
    Disable_Redraw_Routine();
    Set_Redraw_Routine(FUN_56E4C, 1);
    Set_Mirror_Help();
    mirror_left = 0x4B;
    mirror_top = 2;
    if (mirror_wizard != human_player) {
        Set_Draw_To_Back_Page();
        FUN_56E4C();
        Zoom_Window(mirror_left, mirror_top, mirror_left + 0xB3, mirror_top + 0xC3, x1, y1, x2, y2, 1);
    }
    Set_Input_Delay(1);
    done = 0;
    while (!done) {
        Mark_Time();
        Clear_Controls();
        done_key = Add_Click_Area(0, 0, 0x13F, 0xC7, "\x1b", -1);
        key = FUN_1FC38();
        if (key == done_key) {
            Play_Click_Sound();
            done = -1;
        }
        if (!done) {
            Restore_Back_Page_From_Page_2();
            FUN_56E4C();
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
 * Draws a wizard's mirror page (name, relations, treaty, personality, objective, gold, mana, fame,
 * retorts and heroes) and sets the help areas for each line.
 */
void far FUN_56E4C(void)
{
    int i;
    int unused;
    int left;
    int hero;
    signed char *retorts;
    int fame;
    char colors[6];
    int relation;
    int y;
    int width;
    int x0;
    char space[4];
    signed char list[18];
    int helps[18];
    register int count;
    register int x;

    strcpy(space, " ");
    helps[0] = 0x2B5;
    helps[1] = 0x2B6;
    helps[2] = 0x2C1;
    helps[3] = 0x2C2;
    helps[4] = 0x2C3;
    helps[5] = 0x2C4;
    helps[6] = 0x2BD;
    helps[7] = 0x2BB;
    helps[8] = 0x2B7;
    helps[9] = 0x2BC;
    helps[10] = 0x2B8;
    helps[11] = 0x2C5;
    helps[12] = 0x2C6;
    helps[13] = 0x2BE;
    helps[14] = 0x2BF;
    helps[15] = 0x2BA;
    helps[16] = 0x2C0;
    helps[17] = 0x2B9;
    if (mirror_wizard != human_player)
        Redraw_Zoom_Beam();
    Set_Draw_To_Back_Page();
    Draw_Picture(mirror_left, mirror_top, mirror_background_picture);
    Draw_Picture(mirror_left + 11, mirror_top + 11, wizard_portrait_pictures[0]);
    Set_Text_Shadow_Color(0xEA);
    colors[0] = 0x96;
    for (i = 1; i < 6; i++)
        colors[i] = i + 0xB1;
    Set_Font_Colors(4, colors);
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
        strcat(text_buf, (char *)enchantment_upkeep[wizard_records[mirror_wizard].personality + 24]);
        Draw_String(mirror_left + 0x3B, mirror_top + 0x29, text_buf);
        help_regions[16].help_entry = wizard_records[mirror_wizard].personality + 0x30E;
        help_regions[16].x1 = mirror_left + 0x3B;
        help_regions[16].y1 = mirror_top + 0x29;
        help_regions[16].x2 = mirror_left + 0x9F;
        help_regions[16].y2 = mirror_top + 0x30;
        strcpy(text_buf, "Objective:");
        strcat(text_buf, space);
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
    i = mirror_num_books * 8 / 2;
    left = mirror_left + (90 - i);
    for (i = 0; i < mirror_num_books; i++)
        Draw_Picture(left + i * 8, mirror_top + 0x42, mirror_book_pictures[i]);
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
            list[count++] = i;
    }
    if (count > 0) {
        Set_Text_Shadow_Color(0xEA);
        Set_Font_Style_Shadow_Down(1, 15, 0, 0);
        Set_Font_Space_Width(1);
        strcpy(text_buf, "");
        x0 = mirror_left + 13;
        x = x0;
        y = mirror_top + 0x6F;
        if (count > 5)
            y = y - 2;
        unused = 0;
        for (i = 0; i < count; i++) {
            strcpy(text_buf, retort_names[list[i]]);
            if (i + 1 != count) {
                strcat(text_buf, i + 2 == count ? (strcat(text_buf, space), "and") : ",");
                strcat(text_buf, space);
            }
            width = Get_String_Width(text_buf);
            if (x + width > x0 + 0x9B) {
                x = x0;
                y += 7;
            }
            Draw_String(x, y, text_buf);
            help_regions[i + 8].x1 = x;
            help_regions[i + 8].y1 = y;
            help_regions[i + 8].x2 = x + width;
            help_regions[i + 8].y2 = y + 5;
            help_regions[i + 8].help_entry = helps[list[i]];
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
        hero = wizard_records[mirror_wizard].heroes[i].unit_idx;
        if (hero > -1 && unit_list[hero].owner != -1) {
            strcpy(text_buf, wizard_records[mirror_wizard].heroes[i].name);
            strcat(text_buf, space);
            strcat(text_buf, "The");
            strcat(text_buf, space);
            strcat(text_buf, unit_types[unit_list[hero].unit_type].name);
            Draw_String(mirror_left + 13, mirror_top + count * 8 + 0x8E, text_buf);
            count++;
        }
    }
}

/*
 * Allocates the mirror's buffers, loads the wizard's portrait and the spellbook images, and builds
 * the row of book images from the wizard's spell books per realm.
 */
void far FUN_576CB(void)
{
    int k;
    int base;
    register int i;
    register int realm;

    text_buf = Near_Allocate_First(100);
    text_part_buf = Near_Allocate_Next(20);
    mirror_book_pictures = Near_Allocate_Next(40);
    wizard_portrait_pictures[0] = Load_LBX_Entry_Into_Space("LILWIZ", wizard_records[mirror_wizard].portrait * 5 + wizard_records[mirror_wizard].banner, screen_space);
    for (i = 0; i < 18; i++)
        spell_book_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 0x21, screen_space);
    for (i = 0; i < 15; i++)
        treaty_pictures[i] = Append_LBX_Entry_To_Space("MAGIC", i + 0x3C, screen_space);
    mirror_num_books = 0;
    for (realm = 0; realm < 5; realm++) {
        base = realm * 3;
        k = 0;
        for (i = 0; i < wizard_records[mirror_wizard].spell_books[realm]; i++) {
            mirror_book_pictures[mirror_num_books] = spell_book_pictures[base + k];
            k = (k + 1) % 3;
            mirror_num_books++;
        }
    }
}

